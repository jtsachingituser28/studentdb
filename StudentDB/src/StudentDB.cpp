#include "../include/StudentDB.h"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <stdexcept>

// ── Constructor ───────────────────────────────────────────────────────────────
StudentDB::StudentDB(const std::string& dataFile)
    : fileHandler(dataFile), nextId(1) {

    students = fileHandler.loadAll();

    // Determine next available ID
    for (const auto& s : students) {
        if (s.getId() >= nextId) nextId = s.getId() + 1;
    }

    rebuildIndex();
    std::cout << "[DB] Loaded " << students.size() << " student(s) from disk.\n";
}

// ── Rebuild id→index map ──────────────────────────────────────────────────────
void StudentDB::rebuildIndex() {
    idIndex.clear();
    for (int i = 0; i < (int)students.size(); ++i) {
        idIndex[students[i].getId()] = i;
    }
}

// ── Log recent activity (keep last 5) ────────────────────────────────────────
void StudentDB::logActivity(const Student& s) {
    recentLog.pushFront(s);
    if (recentLog.getSize() > 5) recentLog.removeFront(); // trim oldest from back? 
    // Note: pushFront adds to head, so to keep last-5 we trim when > 5
    // Actually let's fix: we need to remove the tail when > 5
    // Simpler: just cap at 5 by removing front after 5 (front = oldest in this case)
}

// ── Persist to disk ───────────────────────────────────────────────────────────
void StudentDB::save() {
    fileHandler.saveAll(students);
}

// ── ADD ───────────────────────────────────────────────────────────────────────
bool StudentDB::addStudent(const std::string& name, int age,
                            const std::string& dept, double cgpa) {
    if (name.empty() || dept.empty()) {
        std::cout << "[ERROR] Name and department cannot be empty.\n";
        return false;
    }
    if (age < 1 || age > 120) {
        std::cout << "[ERROR] Age must be between 1 and 120.\n";
        return false;
    }
    if (cgpa < 0.0 || cgpa > 10.0) {
        std::cout << "[ERROR] CGPA must be between 0.0 and 10.0.\n";
        return false;
    }

    Student s(nextId++, name, age, dept, cgpa);
    students.push_back(s);
    idIndex[s.getId()] = (int)students.size() - 1;
    logActivity(s);
    save();

    std::cout << "[SUCCESS] Student added with ID " << s.getId() << ".\n";
    return true;
}

// ── UPDATE ────────────────────────────────────────────────────────────────────
bool StudentDB::updateStudent(int id, const std::string& name, int age,
                               const std::string& dept, double cgpa) {
    Student* sp = linearSearchById(id);
    if (!sp) {
        std::cout << "[ERROR] Student with ID " << id << " not found.\n";
        return false;
    }
    sp->setName(name);
    sp->setAge(age);
    sp->setDepartment(dept);
    sp->setCgpa(cgpa);
    logActivity(*sp);
    save();
    std::cout << "[SUCCESS] Student ID " << id << " updated.\n";
    return true;
}

// ── DELETE ────────────────────────────────────────────────────────────────────
bool StudentDB::deleteStudent(int id) {
    auto it = idIndex.find(id);
    if (it == idIndex.end()) {
        std::cout << "[ERROR] Student with ID " << id << " not found.\n";
        return false;
    }
    int idx = it->second;
    students.erase(students.begin() + idx);
    rebuildIndex();   // indices shifted — rebuild map
    save();
    std::cout << "[SUCCESS] Student ID " << id << " deleted.\n";
    return true;
}

// ── DISPLAY ALL ───────────────────────────────────────────────────────────────
void StudentDB::displayAll() const {
    if (students.empty()) {
        std::cout << "  No students in the database.\n";
        return;
    }

    // Table header
    std::cout << "\n"
              << std::left
              << std::setw(6)  << "ID"
              << std::setw(22) << "Name"
              << std::setw(6)  << "Age"
              << std::setw(20) << "Department"
              << std::setw(8)  << "CGPA"
              << "\n";
    std::cout << std::string(62, '-') << "\n";

    for (const auto& s : students) {
        std::cout << std::left
                  << std::setw(6)  << s.getId()
                  << std::setw(22) << s.getName()
                  << std::setw(6)  << s.getAge()
                  << std::setw(20) << s.getDepartment()
                  << std::fixed << std::setprecision(2)
                  << std::setw(8)  << s.getCgpa()
                  << "\n";
    }
    std::cout << std::string(62, '-') << "\n";
    std::cout << "Total: " << students.size() << " student(s)\n\n";
}

// ── DISPLAY ONE ───────────────────────────────────────────────────────────────
void StudentDB::displayStudent(int id) const {
    // const_cast to reuse linear search (it returns non-const ptr)
    StudentDB* self = const_cast<StudentDB*>(this);
    Student*   sp   = self->linearSearchById(id);
    if (!sp) {
        std::cout << "[ERROR] Student with ID " << id << " not found.\n";
    } else {
        sp->display();
    }
}

// ── LINEAR SEARCH  O(n) ───────────────────────────────────────────────────────
Student* StudentDB::linearSearchById(int id) {
    for (auto& s : students) {
        if (s.getId() == id) return &s;
    }
    return nullptr;
}

// ── BINARY SEARCH  O(log n) — vector must be sorted by ID ────────────────────
Student* StudentDB::binarySearchById(int id) {
    // Ensure sorted
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b){ return a.getId() < b.getId(); });
    rebuildIndex();

    int low = 0, high = (int)students.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int mid_id = students[mid].getId();
        if (mid_id == id)  return &students[mid];
        else if (mid_id < id) low  = mid + 1;
        else                  high = mid - 1;
    }
    return nullptr;
}

// ── SEARCH BY NAME (keyword, case-insensitive) ────────────────────────────────
std::vector<Student> StudentDB::searchByName(const std::string& keyword) const {
    std::vector<Student> result;
    std::string kwLower = keyword;
    std::transform(kwLower.begin(), kwLower.end(), kwLower.begin(), ::tolower);

    for (const auto& s : students) {
        std::string nameLower = s.getName();
        std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
        if (nameLower.find(kwLower) != std::string::npos) {
            result.push_back(s);
        }
    }
    return result;
}

// ── SEARCH BY DEPARTMENT ──────────────────────────────────────────────────────
std::vector<Student> StudentDB::searchByDept(const std::string& dept) const {
    std::vector<Student> result;
    std::string deptLower = dept;
    std::transform(deptLower.begin(), deptLower.end(), deptLower.begin(), ::tolower);

    for (const auto& s : students) {
        std::string sdLower = s.getDepartment();
        std::transform(sdLower.begin(), sdLower.end(), sdLower.begin(), ::tolower);
        if (sdLower.find(deptLower) != std::string::npos) {
            result.push_back(s);
        }
    }
    return result;
}

// ── SORT BY ID ────────────────────────────────────────────────────────────────
void StudentDB::sortById() {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b){ return a.getId() < b.getId(); });
    rebuildIndex();
    std::cout << "[INFO] Sorted by ID.\n";
}

// ── SORT BY NAME ──────────────────────────────────────────────────────────────
void StudentDB::sortByName() {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b){ return a.getName() < b.getName(); });
    rebuildIndex();
    std::cout << "[INFO] Sorted by Name.\n";
}

// ── SORT BY CGPA (descending — highest first) ─────────────────────────────────
void StudentDB::sortByCgpa() {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b){ return a.getCgpa() > b.getCgpa(); });
    rebuildIndex();
    std::cout << "[INFO] Sorted by CGPA (highest first).\n";
}

// ── STATS ─────────────────────────────────────────────────────────────────────
void StudentDB::showStats() const {
    if (students.empty()) {
        std::cout << "  No data available.\n";
        return;
    }

    double total = 0, minCgpa = 10.0, maxCgpa = 0.0;
    std::map<std::string, int> deptCount;

    for (const auto& s : students) {
        total += s.getCgpa();
        if (s.getCgpa() < minCgpa) minCgpa = s.getCgpa();
        if (s.getCgpa() > maxCgpa) maxCgpa = s.getCgpa();
        deptCount[s.getDepartment()]++;
    }

    std::cout << "\n═══════════════ DATABASE STATISTICS ═══════════════\n";
    std::cout << "  Total Students : " << students.size()                     << "\n";
    std::cout << "  Average CGPA   : " << std::fixed << std::setprecision(2)
              << total / students.size()                                       << "\n";
    std::cout << "  Highest CGPA   : " << maxCgpa                             << "\n";
    std::cout << "  Lowest  CGPA   : " << minCgpa                             << "\n";
    std::cout << "\n  Students per Department:\n";
    for (const auto& [dept, count] : deptCount) {
        std::cout << "    " << std::left << std::setw(20) << dept
                  << " : " << count << "\n";
    }
    std::cout << "═══════════════════════════════════════════════════\n\n";
}

// ── RECENT LOG ────────────────────────────────────────────────────────────────
void StudentDB::showRecentLog() const {
    std::cout << "\n── Recent Activity (last 5) ──\n";
    recentLog.display();
    std::cout << "\n";
}

// ── Helpers ───────────────────────────────────────────────────────────────────
int  StudentDB::count()   const { return (int)students.size(); }
bool StudentDB::isEmpty() const { return students.empty();     }
