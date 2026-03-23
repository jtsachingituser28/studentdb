#include "../include/FileHandler.h"
#include <fstream>
#include <iostream>

FileHandler::FileHandler(const std::string& path) : filePath(path) {}

// ── Check if file exists ──────────────────────────────────────────────────────
bool FileHandler::fileExists() const {
    std::ifstream f(filePath);
    return f.good();
}

// ── Save all students to CSV ──────────────────────────────────────────────────
bool FileHandler::saveAll(const std::vector<Student>& students) const {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "[FileHandler] ERROR: Cannot open file for writing: "
                  << filePath << "\n";
        return false;
    }
    for (const auto& s : students) {
        file << s.serialize() << "\n";
    }
    file.close();
    return true;
}

// ── Load all students from CSV ────────────────────────────────────────────────
std::vector<Student> FileHandler::loadAll() const {
    std::vector<Student> students;
    std::ifstream file(filePath);
    if (!file.is_open()) return students;   // empty — first run

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            try {
                students.push_back(Student::deserialize(line));
            } catch (...) {
                std::cerr << "[FileHandler] Skipping corrupt line: " << line << "\n";
            }
        }
    }
    file.close();
    return students;
}
