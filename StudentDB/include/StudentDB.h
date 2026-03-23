#pragma once
#include "Student.h"
#include "LinkedList.h"
#include "FileHandler.h"
#include <vector>
#include <map>
#include <string>

// ─────────────────────────────────────────────
//  StudentDB — core CRUD + search + sort engine
// ─────────────────────────────────────────────
class StudentDB {
private:
    std::vector<Student>            students;     // primary in-memory store (STL vector)
    std::map<int, int>              idIndex;      // id → vector-index map for O(log n) lookup
    LinkedList                      recentLog;    // last 5 operations (linked list)
    FileHandler                     fileHandler;
    int                             nextId;

    void   rebuildIndex();
    void   logActivity(const Student& s);
    void   save();

public:
    explicit StudentDB(const std::string& dataFile = "data/students.csv");

    // ── CRUD ──────────────────────────────────
    bool addStudent(const std::string& name, int age,
                    const std::string& dept, double cgpa);
    bool updateStudent(int id, const std::string& name, int age,
                       const std::string& dept, double cgpa);
    bool deleteStudent(int id);
    void displayAll()      const;
    void displayStudent(int id) const;

    // ── SEARCH ────────────────────────────────
    Student* linearSearchById(int id);                        // O(n)
    Student* binarySearchById(int id);                        // O(log n) — requires sorted vector
    std::vector<Student> searchByName(const std::string& keyword) const;
    std::vector<Student> searchByDept(const std::string& dept)    const;

    // ── SORT ──────────────────────────────────
    void sortById();
    void sortByName();
    void sortByCgpa();

    // ── STATS ─────────────────────────────────
    void showStats()        const;
    void showRecentLog()    const;

    // ── UTILITY ───────────────────────────────
    int  count()            const;
    bool isEmpty()          const;
};
