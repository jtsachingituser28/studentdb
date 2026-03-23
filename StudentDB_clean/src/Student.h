#pragma once
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

// ─────────────────────────────────────────────
//  Student Entity
// ─────────────────────────────────────────────
class Student {
public:
    int    id;
    string name;
    int    age;
    string department;
    float  gpa;

    // Default constructor
    Student() : id(0), age(0), gpa(0.0f) {}

    // Parameterized constructor
    Student(int id, const string& name, int age,
            const string& department, float gpa)
        : id(id), name(name), age(age),
          department(department), gpa(gpa) {}

    // Copy constructor
    Student(const Student& other)
        : id(other.id), name(other.name), age(other.age),
          department(other.department), gpa(other.gpa) {}

    // Destructor
    ~Student() {}

    // Display student record
    void display() const {
        cout << left
             << setw(6)  << id
             << setw(22) << name
             << setw(5)  << age
             << setw(20) << department
             << fixed << setprecision(2) << gpa
             << "\n";
    }

    // Serialize to CSV string
    string toCSV() const {
        return to_string(id)    + "," +
               name             + "," +
               to_string(age)   + "," +
               department       + "," +
               to_string(gpa);
    }

    // Comparison operators (used for sorting / searching)
    bool operator==(const Student& o) const { return id == o.id; }
    bool operator< (const Student& o) const { return id < o.id;  }
    bool operator> (const Student& o) const { return id > o.id;  }
};
