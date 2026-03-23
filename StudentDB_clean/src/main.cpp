// ─────────────────────────────────────────────────────────────────
//  StudentDB — Command Line Student Management System
//  Tech    : C++17, File I/O, STL (vector, map), Linked List
//  Author  : Sachin Thiagarajan
// ─────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
#include <limits>
#include "StudentManager.h"

using namespace std;

const string DATA_FILE = "data/students.csv";

void printBanner() {
    cout << "\n";
    cout << "  +======================================================+\n";
    cout << "  |        STUDENT DB  -- Management System              |\n";
    cout << "  |       C++ | STL | Linked List | File I/O             |\n";
    cout << "  +======================================================+\n\n";
}

void printMenu() {
    cout << "\n  +------------------------------------------+\n";
    cout << "  |              MAIN MENU                   |\n";
    cout << "  +------------------------------------------+\n";
    cout << "  |  [1]  Add Student                        |\n";
    cout << "  |  [2]  Display All Students               |\n";
    cout << "  |  [3]  Search Student                     |\n";
    cout << "  |  [4]  Update Student                     |\n";
    cout << "  |  [5]  Delete Student                     |\n";
    cout << "  |  [6]  Sort Students                      |\n";
    cout << "  |  [7]  Department Summary                 |\n";
    cout << "  |  [8]  Recently Added (Linked List)       |\n";
    cout << "  |  [9]  Statistics                         |\n";
    cout << "  |  [0]  Exit                               |\n";
    cout << "  +------------------------------------------+\n";
    cout << "  Choice: ";
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    printBanner();

    StudentManager db(DATA_FILE);

    int choice;
    do {
        printMenu();

        if (!(cin >> choice)) {
            clearInput();
            cout << "  [ERROR] Please enter a valid number.\n";
            continue;
        }

        switch (choice) {
            case 1: db.addStudent();        break;
            case 2: db.displayAll();        break;
            case 3: db.searchMenu();        break;
            case 4: db.updateStudent();     break;
            case 5: db.deleteStudent();     break;
            case 6: db.sortMenu();          break;
            case 7: db.departmentSummary(); break;
            case 8: db.showRecentlyAdded(); break;
            case 9: db.showStatistics();    break;
            case 0:
                cout << "\n  Goodbye! Data saved to " << DATA_FILE << "\n\n";
                break;
            default:
                cout << "  [ERROR] Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
