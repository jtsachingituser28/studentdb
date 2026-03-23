# StudentDB — Command Line Student Management System

A fully featured CLI-based student record management system built in **C++17**.

## Tech Stack
- **Language**: C++17
- **Data Structures**: STL `vector`, `map`; custom singly `LinkedList`
- **Algorithms**: Linear Search (name/dept), Binary Search (ID)
- **Sorting**: `std::sort` with lambda comparators (by ID, name, GPA)
- **Persistence**: File I/O via CSV using `fstream`
- **OOP**: Classes, constructors, destructors, pointers, memory management

---

## Features

| Feature | Description |
|---|---|
| Add Student | Auto-incremented ID, stores name/age/dept/GPA |
| Display All | Tabular view of all records |
| Search by ID | Binary Search (O log n) |
| Search by Name | Linear Search (partial match) |
| Search by Dept | Linear Search (partial match) |
| Update | Edit any field of an existing student |
| Delete | Remove student by ID with confirmation |
| Sort | By ID / Name / GPA |
| Dept Summary | Count + Average GPA per department using `map` |
| Recently Added | Linked List showing session additions |
| Statistics | Total, Avg GPA, Top/Lowest performer |
| Persistence | Auto-loads on start, auto-saves on every change |

---

## Project Structure

```
StudentDB/
├── src/
│   ├── main.cpp          # Entry point & menu loop
│   ├── Student.h         # Student class (OOP)
│   ├── LinkedList.h      # Custom linked list (pointers)
│   ├── FileIO.h          # CSV file persistence
│   └── StudentManager.h  # Core CRUD + search + sort logic
├── data/
│   └── students.csv      # Auto-created on first run
├── Makefile
└── README.md
```

---

## How to Build & Run

### Linux / macOS
```bash
make
./studentdb
```

### Windows (MinGW / g++)
```bash
make windows
studentdb.exe
```

### Manual compile
```bash
g++ -std=c++17 -Wall -O2 src/main.cpp -o studentdb
mkdir data
./studentdb
```

---

## Data Storage

Records are saved as CSV in `data/students.csv`:
```
# Format: id,name,age,department,gpa
1,Sachin Thiagarajan,20,Information Technology,9.10
2,Pranav Kumar,21,Computer Science,8.75
```

---

## Concepts Demonstrated (from Resume)

- **STL vectors and maps** — primary store + department index
- **File I/O** — `fstream` CSV read/write for persistence across sessions
- **Linked List** — custom node-based list for recently added students
- **Linear & Binary Search** — linear for name/dept, binary for ID
- **Sorting algorithms** — lambda-based `std::sort`
- **Pointers & memory management** — `new`/`delete` in LinkedList nodes
- **OOP** — classes, constructors, destructors, encapsulation
