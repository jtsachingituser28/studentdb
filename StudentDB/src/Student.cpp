#include "../include/Student.h"
#include <sstream>
#include <iomanip>

// ── Constructors ──────────────────────────────────────────────────────────────
Student::Student()
    : id(0), name(""), age(0), department(""), cgpa(0.0) {}

Student::Student(int id, const std::string& name, int age,
                 const std::string& department, double cgpa)
    : id(id), name(name), age(age), department(department), cgpa(cgpa) {}

// ── Getters ───────────────────────────────────────────────────────────────────
int         Student::getId()         const { return id;         }
std::string Student::getName()       const { return name;       }
int         Student::getAge()        const { return age;        }
std::string Student::getDepartment() const { return department; }
double      Student::getCgpa()       const { return cgpa;       }

// ── Setters ───────────────────────────────────────────────────────────────────
void Student::setId(int i)                     { id = i;           }
void Student::setName(const std::string& n)    { name = n;         }
void Student::setAge(int a)                    { age = a;          }
void Student::setDepartment(const std::string& d) { department = d; }
void Student::setCgpa(double c)                { cgpa = c;         }

// ── Display ───────────────────────────────────────────────────────────────────
void Student::display() const {
    std::cout << "┌─────────────────────────────────────┐\n";
    std::cout << "│  ID         : " << std::left << std::setw(22) << id         << "│\n";
    std::cout << "│  Name       : " << std::left << std::setw(22) << name       << "│\n";
    std::cout << "│  Age        : " << std::left << std::setw(22) << age        << "│\n";
    std::cout << "│  Department : " << std::left << std::setw(22) << department << "│\n";
    std::cout << "│  CGPA       : " << std::left << std::setw(22) << std::fixed
              << std::setprecision(2) << cgpa << "│\n";
    std::cout << "└─────────────────────────────────────┘\n";
}

// ── Serialization (CSV) ───────────────────────────────────────────────────────
std::string Student::serialize() const {
    std::ostringstream oss;
    oss << id << "," << name << "," << age << ","
        << department << "," << std::fixed << std::setprecision(2) << cgpa;
    return oss.str();
}

Student Student::deserialize(const std::string& line) {
    std::istringstream ss(line);
    std::string token;
    Student s;

    std::getline(ss, token, ','); s.setId(std::stoi(token));
    std::getline(ss, token, ','); s.setName(token);
    std::getline(ss, token, ','); s.setAge(std::stoi(token));
    std::getline(ss, token, ','); s.setDepartment(token);
    std::getline(ss, token, ','); s.setCgpa(std::stod(token));

    return s;
}

// ── Operators ─────────────────────────────────────────────────────────────────
bool Student::operator<(const Student& other) const {
    return id < other.id;
}

bool Student::operator==(const Student& other) const {
    return id == other.id;
}
