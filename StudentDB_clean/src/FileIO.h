#pragma once
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include "Student.h"

using namespace std;

// ─────────────────────────────────────────────
//  File I/O — CSV-based persistence
//  Load students from file on startup,
//  Save to file on every modification
// ─────────────────────────────────────────────
class FileIO {
private:
    string filepath;

    // Parse a single CSV line into a Student
    Student* parseLine(const string& line) {
        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 5) return nullptr;

        try {
            int   id   = stoi(tokens[0]);
            string name = tokens[1];
            int   age  = stoi(tokens[2]);
            string dept = tokens[3];
            float gpa  = stof(tokens[4]);
            return new Student(id, name, age, dept, gpa);
        } catch (...) {
            return nullptr;
        }
    }

public:
    // Constructor
    explicit FileIO(const string& path) : filepath(path) {}

    // Load all students from file → returns vector of Student pointers
    vector<Student*> loadAll() {
        vector<Student*> result;
        ifstream file(filepath);

        if (!file.is_open()) {
            // File doesn't exist yet — first run
            return result;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue; // skip comments/blanks
            Student* s = parseLine(line);
            if (s) result.push_back(s);
        }

        file.close();
        return result;
    }

    // Save all students (overwrites file)
    bool saveAll(const vector<Student*>& students) {
        ofstream file(filepath, ios::trunc);

        if (!file.is_open()) {
            cerr << "  [ERROR] Cannot open file for writing: " << filepath << "\n";
            return false;
        }

        file << "# StudentDB Data File — DO NOT EDIT MANUALLY\n";
        file << "# Format: id,name,age,department,gpa\n";

        for (const Student* s : students) {
            file << s->toCSV() << "\n";
        }

        file.close();
        return true;
    }

    // Get filepath
    string getFilepath() const { return filepath; }
};
