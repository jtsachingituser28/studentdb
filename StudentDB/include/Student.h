#pragma once
#include <string>
#include <iostream>

// ─────────────────────────────────────────────
//  Student entity — encapsulates all student data
// ─────────────────────────────────────────────
class Student {
private:
    int         id;
    std::string name;
    int         age;
    std::string department;
    double      cgpa;

public:
    // Constructors
    Student();
    Student(int id, const std::string& name, int age,
            const std::string& department, double cgpa);

    // Getters
    int         getId()         const;
    std::string getName()       const;
    int         getAge()        const;
    std::string getDepartment() const;
    double      getCgpa()       const;

    // Setters
    void setId(int id);
    void setName(const std::string& name);
    void setAge(int age);
    void setDepartment(const std::string& dept);
    void setCgpa(double cgpa);

    // Utility
    void        display()                          const;
    std::string serialize()                        const;  // CSV line
    static Student deserialize(const std::string& line);   // parse CSV

    // Comparison operators (used for sorting & searching)
    bool operator<(const Student& other) const;
    bool operator==(const Student& other) const;
};
