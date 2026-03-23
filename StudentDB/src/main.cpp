#include "../include/StudentDB.h"
#include <iostream>
#include <string>
#include <limits>

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int getInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clearInput(); return val; }
        std::cout << "  [!] Invalid input. Please enter a number.\n";
        clearInput();
    }
}

static double getDouble(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clearInput(); return val; }
        std::cout << "  [!] Invalid input.\n";
        clearInput();
    }
}

static std::string getString(const std::string& prompt) {
    std::string val;
    std::cout << prompt;
    std::getline(std::cin, val);
    return val;
}

static void printHeader() {
    std::cout << "\n╔══════════════════════════════════════════╗\n";
    std::cout << "║        STUDENT DATABASE MANAGER          ║\n";
    std::cout << "║   C++ | STL | File I/O | OOP | DSA       ║\n";
    std::cout << "╚══════════════════════════════════════════╝\n";
}

static void printMenu() {
    std::cout << "\n┌──────────────── MAIN MENU ───────────────┐\n";
    std::cout << "│  1. Add Student                          │\n";
    std::cout << "│  2. View All Students                    │\n";
    std::cout << "│  3. Search Student by ID                 │\n";
    std::cout << "│  4. Search Student by Name               │\n";
    std::cout << "│  5. Search Student by Department         │\n";
    std::cout << "│  6. Update Student                       │\n";
    std::cout << "│  7. Delete Student                       │\n";
    std::cout << "│  8. Sort Students                        │\n";
    std::cout << "│  9. Database Statistics                  │\n";
    std::cout << "│ 10. Recent Activity Log                  │\n";
    std::cout << "│  0. Exit                                 │\n";
    std::cout << "└──────────────────────────────────────────┘\n";
    std::cout << "  Enter choice: ";
}

int main() {
    printHeader();

    // Create data folder if needed
    system("mkdir data 2>nul");

    StudentDB db("data/students.csv");

    int choice;
    bool running = true;

    while (running) {
        printMenu();
        choice = getInt("");

        switch (choice) {
        case 1: {
            std::cout << "\n── Add New Student ──\n";
            std::string name = getString("  Name       : ");
            int    age       = getInt   ("  Age        : ");
            std::string dept = getString("  Department : ");
            double cgpa      = getDouble("  CGPA (0-10): ");
            db.addStudent(name, age, dept, cgpa);
            break;
        }
        case 2: {
            std::cout << "\n── All Students ──\n";
            db.displayAll();
            break;
        }
        case 3: {
            int id = getInt("\n  Enter Student ID: ");
            Student* sp = db.linearSearchById(id);
            if (sp) sp->display();
            else    std::cout << "  Student with ID " << id << " not found.\n";
            break;
        }
        case 4: {
            std::string kw = getString("\n  Enter name keyword: ");
            auto results = db.searchByName(kw);
            if (results.empty()) std::cout << "  No students found.\n";
            else for (auto& s : results) s.display();
            break;
        }
        case 5: {
            std::string dept = getString("\n  Enter department: ");
            auto results = db.searchByDept(dept);
            if (results.empty()) std::cout << "  No students found.\n";
            else for (auto& s : results) s.display();
            break;
        }
        case 6: {
            int id = getInt("\n  Enter Student ID to update: ");
            db.displayStudent(id);
            std::string name = getString("  New Name       : ");
            int    age       = getInt   ("  New Age        : ");
            std::string dept = getString("  New Department : ");
            double cgpa      = getDouble("  New CGPA       : ");
            db.updateStudent(id, name, age, dept, cgpa);
            break;
        }
        case 7: {
            int id = getInt("\n  Enter Student ID to delete: ");
            db.displayStudent(id);
            std::string confirm = getString("  Confirm delete? (yes/no): ");
            if (confirm == "yes" || confirm == "y") db.deleteStudent(id);
            else std::cout << "  Delete cancelled.\n";
            break;
        }
        case 8: {
            std::cout << "\n  Sort by: 1.ID  2.Name  3.CGPA\n  Choice: ";
            int s = getInt("");
            if      (s == 1) db.sortById();
            else if (s == 2) db.sortByName();
            else if (s == 3) db.sortByCgpa();
            db.displayAll();
            break;
        }
        case 9:  db.showStats();     break;
        case 10: db.showRecentLog(); break;
        case 0:
            std::cout << "\n  Goodbye! All data saved.\n\n";
            running = false;
            break;
        default:
            std::cout << "\n  [!] Invalid choice.\n";
        }
    }
    return 0;
}