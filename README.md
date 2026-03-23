# StudentDB — Command Line Student Management System

![C++](https://img.shields.io/badge/C++-17-blue?style=flat&logo=cplusplus)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20Mac-lightgrey)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

> A menu-driven CLI application to manage student records using C++17, demonstrating OOP, STL, File I/O, Data Structures, and Search/Sort algorithms.

---

## 📸 Preview

```
╔══════════════════════════════════════════╗
║        STUDENT DATABASE MANAGER          ║
║   C++ | STL | File I/O | OOP | DSA       ║
╚══════════════════════════════════════════╝

┌──────────────── MAIN MENU ───────────────┐
│  1. Add Student                          │
│  2. View All Students                    │
│  3. Search Student by ID                 │
│  4. Search Student by Name               │
│  5. Search Student by Department         │
│  6. Update Student                       │
│  7. Delete Student                       │
│  8. Sort Students                        │
│  9. Database Statistics                  │
│ 10. Recent Activity Log                  │
│  0. Exit                                 │
└──────────────────────────────────────────┘
```

---

## 🧠 Key Concepts Used

| Concept | Implementation |
|---|---|
| **OOP** | 4 Classes — Student, StudentDB, FileHandler, LinkedList |
| **STL Vector** | Primary in-memory student storage |
| **STL Map** | ID → Index mapping for O(log n) lookup |
| **Linked List** | Raw pointer singly linked list for activity log |
| **Linear Search** | O(n) search by ID through vector |
| **Binary Search** | O(log n) search — sorts vector first |
| **STL Sort** | Lambda comparators for ID, Name, CGPA |
| **File I/O** | CSV read/write using fstream for persistence |
| **Pointers** | Raw pointer Node* in LinkedList |
| **Memory Management** | Manual new/delete in LinkedList destructor |
| **Encapsulation** | All fields private with getters/setters |

---

## 📁 Project Structure

```
StudentDB/
├── include/
│   ├── Student.h          # Student entity class
│   ├── LinkedList.h       # Singly linked list (activity log)
│   ├── FileHandler.h      # CSV persistence layer
│   └── StudentDB.h        # Core database engine
├── src/
│   ├── main.cpp           # Menu-driven CLI entry point
│   ├── Student.cpp        # OOP entity implementation
│   ├── LinkedList.cpp     # Raw pointer linked list
│   ├── FileHandler.cpp    # CSV read/write
│   └── StudentDB.cpp      # CRUD + Search + Sort engine
├── data/
│   └── students.csv       # Auto-created on first run
├── Makefile
└── README.md
```

---

## ✨ Features

- ✅ **Add Student** — Name, Age, Department, CGPA with validation
- ✅ **View All Students** — Clean tabular display
- ✅ **Search by ID** — Choose Linear O(n) or Binary O(log n)
- ✅ **Search by Name** — Case-insensitive keyword search
- ✅ **Search by Department** — Keyword matching
- ✅ **Update Student** — Edit any field
- ✅ **Delete Student** — With confirmation prompt
- ✅ **Sort** — By ID / Name / CGPA (highest first)
- ✅ **Statistics** — Average CGPA, highest, lowest, dept breakdown
- ✅ **Recent Activity Log** — Last 5 operations via linked list
- ✅ **Data Persistence** — Auto saves to CSV across sessions

---

## 🚀 How to Build & Run

### Prerequisites
- g++ compiler with C++17 support
- Windows: [Download MinGW](https://winlibs.com)

### Windows (MinGW)
```bash
# Build
g++ -std=c++17 src/main.cpp src/Student.cpp src/LinkedList.cpp src/FileHandler.cpp src/StudentDB.cpp -Iinclude -o StudentDB

# Run
./StudentDB.exe
```

### Linux / macOS
```bash
make
./StudentDB
```

---

## 🏗️ Architecture

```
main.cpp
   │
   └── StudentDB
         ├── vector<Student>      ← Primary storage
         ├── map<int, int>        ← ID → Index mapping
         ├── LinkedList           ← Activity log (raw pointers)
         └── FileHandler          ← CSV persistence
```

---

## 📊 Time Complexity

| Operation | Complexity |
|---|---|
| Add Student | O(log n) — map insert |
| Delete Student | O(n) — vector erase + rebuild map |
| Linear Search | O(n) |
| Binary Search | O(n log n) first call, O(log n) after sort |
| Sort | O(n log n) — STL sort |
| View All | O(n) |

---

## 👨‍💻 Author

**Sachin Thiagarajan**
- 🎓 B.Tech Information Technology — SKCET, Coimbatore
- 💼 Full Stack Developer
- 🔗 [GitHub](https://github.com/jtsachingituser28)

---

## 📅 Timeline
**October 2025 – December 2025**
