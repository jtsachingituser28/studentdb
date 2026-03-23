#pragma once
#include "Student.h"
#include <vector>
#include <string>

// ─────────────────────────────────────────────
//  FileHandler — CSV-based persistence layer
// ─────────────────────────────────────────────
class FileHandler {
private:
    std::string filePath;

public:
    explicit FileHandler(const std::string& path);

    bool                  saveAll(const std::vector<Student>& students) const;
    std::vector<Student>  loadAll()                                      const;
    bool                  fileExists()                                   const;
};
