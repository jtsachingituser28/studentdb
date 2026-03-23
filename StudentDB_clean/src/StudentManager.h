#pragma once
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include "Student.h"
#include "LinkedList.h"
#include "FileIO.h"

using namespace std;

// ─────────────────────────────────────────────
//  StudentManager
//  Core business logic layer
//  Uses: vector, map (STL), LinkedList (custom),
//        linear search, binary search, sorting
// ─────────────────────────────────────────────
class StudentManager {
private:
    vector<Student*>      students;      // primary in-memory store
    map<int, Student*>    idIndex;       // fast O(log n) lookup by ID
    map<string, vector<Student*>> deptIndex; // department grouping
    LinkedList            recentActions; // tracks recently added students
    FileIO*               fileIO;        // persistence handler
    int                   nextId;        // auto-increment ID

    // ── Print table header ──────────────────
    void printHeader() const {
        cout << "\n  " << string(58, '-') << "\n";
        cout << "  " << left
             << setw(6)  << "ID"
             << setw(22) << "Name"
             << setw(5)  << "Age"
             << setw(20) << "Department"
             << "GPA"
             << "\n";
        cout << "  " << string(58, '-') << "\n  ";
    }

    void printFooter() const {
        cout << "  " << string(58, '-') << "\n";
    }

    // ── Sync map indices after any change ───
    void rebuildIndices() {
        idIndex.clear();
        deptIndex.clear();
        for (Student* s : students) {
            idIndex[s->id]              = s;
            deptIndex[s->department].push_back(s);
        }
    }

    // ── Persist to disk ─────────────────────
    void persist() {
        fileIO->saveAll(students);
    }

    // ── Sort vector by ID (for binary search) ──
    void sortById() {
        sort(students.begin(), students.end(),
             [](Student* a, Student* b){ return a->id < b->id; });
    }

    // ── Sort vector by name ─────────────────
    void sortByName() {
        sort(students.begin(), students.end(),
             [](Student* a, Student* b){ return a->name < b->name; });
    }

    // ── Sort vector by GPA descending ───────
    void sortByGPA() {
        sort(students.begin(), students.end(),
             [](Student* a, Student* b){ return a->gpa > b->gpa; });
    }

    // ── Binary Search by ID (requires sorted by ID) ──
    Student* binarySearchById(int id) {
        sortById();
        int lo = 0, hi = (int)students.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (students[mid]->id == id) return students[mid];
            else if (students[mid]->id < id) lo = mid + 1;
            else hi = mid - 1;
        }
        return nullptr;
    }

    // ── Linear Search by Name ───────────────
    vector<Student*> linearSearchByName(const string& name) const {
        vector<Student*> results;
        string lname = name;
        transform(lname.begin(), lname.end(), lname.begin(), ::tolower);

        for (Student* s : students) {
            string sname = s->name;
            transform(sname.begin(), sname.end(), sname.begin(), ::tolower);
            if (sname.find(lname) != string::npos) {
                results.push_back(s);
            }
        }
        return results;
    }

    // ── Linear Search by Department ─────────
    vector<Student*> linearSearchByDept(const string& dept) const {
        vector<Student*> results;
        string ldept = dept;
        transform(ldept.begin(), ldept.end(), ldept.begin(), ::tolower);

        for (Student* s : students) {
            string sd = s->department;
            transform(sd.begin(), sd.end(), sd.begin(), ::tolower);
            if (sd.find(ldept) != string::npos) results.push_back(s);
        }
        return results;
    }

public:
    // Constructor — loads data from file
    explicit StudentManager(const string& dataFile) {
        fileIO = new FileIO(dataFile);
        nextId = 1;

        vector<Student*> loaded = fileIO->loadAll();
        for (Student* s : loaded) {
            students.push_back(s);
            if (s->id >= nextId) nextId = s->id + 1;
        }
        rebuildIndices();

        cout << "  [DB] Loaded " << students.size()
             << " student(s) from " << dataFile << "\n";
    }

    // Destructor — free memory
    ~StudentManager() {
        for (Student* s : students) delete s;
        students.clear();
        delete fileIO;
    }

    // ══════════════════════════════════════════
    //  1. ADD STUDENT
    // ══════════════════════════════════════════
    void addStudent() {
        cout << "\n  ── Add New Student ──────────────────────\n";

        string name, dept;
        int    age;
        float  gpa;

        cout << "  Name       : "; cin.ignore(); getline(cin, name);
        cout << "  Age        : "; cin >> age;
        cout << "  Department : "; cin.ignore(); getline(cin, dept);
        cout << "  GPA (0-10) : "; cin >> gpa;

        if (name.empty() || dept.empty() || age <= 0 || gpa < 0 || gpa > 10) {
            cout << "  [ERROR] Invalid input. Student not added.\n";
            return;
        }

        Student* s = new Student(nextId++, name, age, dept, gpa);
        students.push_back(s);
        idIndex[s->id] = s;
        deptIndex[s->department].push_back(s);

        // Also insert in linked list (recently added)
        Student* copy = new Student(*s);
        recentActions.insertHead(copy);

        persist();
        cout << "  [OK] Student added with ID: " << s->id << "\n";
    }

    // ══════════════════════════════════════════
    //  2. DISPLAY ALL
    // ══════════════════════════════════════════
    void displayAll() const {
        if (students.empty()) {
            cout << "\n  No students found.\n";
            return;
        }
        printHeader();
        for (Student* s : students) {
            cout << "  ";
            s->display();
        }
        printFooter();
        cout << "  Total: " << students.size() << " student(s)\n";
    }

    // ══════════════════════════════════════════
    //  3. SEARCH
    // ══════════════════════════════════════════
    void searchMenu() {
        cout << "\n  ── Search Student ───────────────────────\n";
        cout << "  [1] Search by ID   (Binary Search)\n";
        cout << "  [2] Search by Name (Linear Search)\n";
        cout << "  [3] Search by Dept (Linear Search)\n";
        cout << "  Choice: ";

        int ch; cin >> ch;

        if (ch == 1) {
            cout << "  Enter ID: "; int id; cin >> id;
            Student* s = binarySearchById(id);
            if (s) { printHeader(); cout << "  "; s->display(); printFooter(); }
            else cout << "  [NOT FOUND] No student with ID " << id << "\n";

        } else if (ch == 2) {
            cout << "  Enter Name (partial ok): ";
            string name; cin.ignore(); getline(cin, name);
            auto results = linearSearchByName(name);
            if (results.empty()) cout << "  [NOT FOUND]\n";
            else {
                printHeader();
                for (Student* s : results) { cout << "  "; s->display(); }
                printFooter();
                cout << "  Found: " << results.size() << " match(es)\n";
            }

        } else if (ch == 3) {
            cout << "  Enter Department (partial ok): ";
            string dept; cin.ignore(); getline(cin, dept);
            auto results = linearSearchByDept(dept);
            if (results.empty()) cout << "  [NOT FOUND]\n";
            else {
                printHeader();
                for (Student* s : results) { cout << "  "; s->display(); }
                printFooter();
                cout << "  Found: " << results.size() << " match(es)\n";
            }
        } else {
            cout << "  Invalid choice.\n";
        }
    }

    // ══════════════════════════════════════════
    //  4. UPDATE
    // ══════════════════════════════════════════
    void updateStudent() {
        cout << "\n  ── Update Student ───────────────────────\n";
        cout << "  Enter ID to update: "; int id; cin >> id;

        Student* s = binarySearchById(id);
        if (!s) { cout << "  [NOT FOUND]\n"; return; }

        cout << "  Current record:\n  ";
        printHeader(); cout << "  "; s->display(); printFooter();

        cout << "  What to update?\n";
        cout << "  [1] Name  [2] Age  [3] Department  [4] GPA  [5] All\n";
        cout << "  Choice: "; int ch; cin >> ch;

        cin.ignore();
        if (ch == 1 || ch == 5) {
            cout << "  New Name: "; getline(cin, s->name);
        }
        if (ch == 2 || ch == 5) {
            cout << "  New Age: "; cin >> s->age; cin.ignore();
        }
        if (ch == 3 || ch == 5) {
            cout << "  New Department: "; getline(cin, s->department);
        }
        if (ch == 4 || ch == 5) {
            cout << "  New GPA: "; cin >> s->gpa;
        }

        rebuildIndices();
        persist();
        cout << "  [OK] Student ID " << id << " updated.\n";
    }

    // ══════════════════════════════════════════
    //  5. DELETE
    // ══════════════════════════════════════════
    void deleteStudent() {
        cout << "\n  ── Delete Student ───────────────────────\n";
        cout << "  Enter ID to delete: "; int id; cin >> id;

        auto it = find_if(students.begin(), students.end(),
                          [id](Student* s){ return s->id == id; });

        if (it == students.end()) {
            cout << "  [NOT FOUND] No student with ID " << id << "\n";
            return;
        }

        cout << "  Confirm delete? Student: " << (*it)->name
             << " [y/n]: "; char c; cin >> c;
        if (c != 'y' && c != 'Y') { cout << "  Cancelled.\n"; return; }

        delete *it;
        students.erase(it);
        rebuildIndices();
        persist();
        cout << "  [OK] Student ID " << id << " deleted.\n";
    }

    // ══════════════════════════════════════════
    //  6. SORT
    // ══════════════════════════════════════════
    void sortMenu() {
        cout << "\n  ── Sort Students ────────────────────────\n";
        cout << "  [1] Sort by ID\n";
        cout << "  [2] Sort by Name\n";
        cout << "  [3] Sort by GPA (highest first)\n";
        cout << "  Choice: "; int ch; cin >> ch;

        if      (ch == 1) { sortById();   cout << "  Sorted by ID.\n"; }
        else if (ch == 2) { sortByName(); cout << "  Sorted by Name.\n"; }
        else if (ch == 3) { sortByGPA();  cout << "  Sorted by GPA.\n"; }
        else { cout << "  Invalid choice.\n"; return; }

        displayAll();
    }

    // ══════════════════════════════════════════
    //  7. DEPARTMENT SUMMARY (Map usage)
    // ══════════════════════════════════════════
    void departmentSummary() {
        rebuildIndices();
        cout << "\n  ── Department Summary ───────────────────\n";
        if (deptIndex.empty()) { cout << "  No data.\n"; return; }

        cout << "  " << left << setw(25) << "Department"
             << setw(10) << "Count"
             << "Avg GPA\n";
        cout << "  " << string(45, '-') << "\n";

        for (auto& [dept, vec] : deptIndex) {
            float total = 0;
            for (Student* s : vec) total += s->gpa;
            float avg = vec.empty() ? 0 : total / vec.size();

            cout << "  " << left << setw(25) << dept
                 << setw(10) << vec.size()
                 << fixed << setprecision(2) << avg << "\n";
        }
    }

    // ══════════════════════════════════════════
    //  8. RECENTLY ADDED (Linked List showcase)
    // ══════════════════════════════════════════
    void showRecentlyAdded() {
        cout << "\n  ── Recently Added (Linked List) ─────────\n";
        if (recentActions.isEmpty()) {
            cout << "  No students added in this session.\n";
            return;
        }
        printHeader();
        recentActions.displayAll();
        printFooter();
    }

    // ══════════════════════════════════════════
    //  9. STATISTICS
    // ══════════════════════════════════════════
    void showStatistics() {
        if (students.empty()) { cout << "\n  No data.\n"; return; }

        float total = 0, maxGPA = -1, minGPA = 11;
        Student *topSt = nullptr, *lowSt = nullptr;

        for (Student* s : students) {
            total += s->gpa;
            if (s->gpa > maxGPA) { maxGPA = s->gpa; topSt = s; }
            if (s->gpa < minGPA) { minGPA = s->gpa; lowSt = s; }
        }

        cout << "\n  ── Statistics ───────────────────────────\n";
        cout << "  Total Students : " << students.size() << "\n";
        cout << "  Average GPA    : " << fixed << setprecision(2)
             << total / students.size() << "\n";
        if (topSt) cout << "  Highest GPA    : " << maxGPA
                        << " (" << topSt->name << ")\n";
        if (lowSt) cout << "  Lowest GPA     : " << minGPA
                        << " (" << lowSt->name << ")\n";
        cout << "  Departments    : " << deptIndex.size() << "\n";
    }
};
