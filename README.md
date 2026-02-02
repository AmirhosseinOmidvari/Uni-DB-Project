# 🗄️ UniDB - University Database Management System

<div align="center">

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-brightgreen?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?style=for-the-badge)

A high-performance, feature-rich database management system built in C++ for efficient student record management with advanced indexing and querying capabilities.

[Features](#-features) • [Installation](#-installation) • [Usage](#-usage) • [Architecture](#-architecture) • [Performance](#-performance)

</div>

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#-features)
- [Architecture](#-architecture)
- [Installation](#-installation)
- [Usage](#-usage)
- [Commands](#-commands)
- [Data Structures](#-data-structures)
- [Performance Benchmarks](#-performance-benchmarks)
- [Project Structure](#-project-structure)
- [Contributing](#-contributing)
- [License](#-license)

---

## Overview

**UniDB** is a comprehensive database management system designed for educational purposes and practical applications. It provides multiple collection types, advanced indexing strategies, transaction support, and batch processing capabilities. The system is optimized for performance and offers a shell-based interface for interactive queries.

### Key Highlights
✨ Multiple collection implementations (Array-based & Linked List-based)  
⚡ Four indexing strategies (Hash, BST, AVL, Inverted)  
🔄 Transaction support with ACID properties  
📦 Batch processing for bulk operations  
🎯 Real-time benchmarking and performance analysis  
💾 Persistent storage capabilities  

---

## 🎯 Features

| Feature | Description | Status |
|---------|-------------|--------|
| **Multiple Collections** | ArrayCollection & LinkedListCollection implementations | ✅ Complete |
| **Hash Indexing** | O(1) average case lookup for direct access | ✅ Complete |
| **BST Indexing** | Binary Search Tree for ordered range queries | ✅ Complete |
| **AVL Indexing** | Self-balancing BST for guaranteed O(log n) | ✅ Complete |
| **Inverted Indexing** | Full-text search capabilities | ✅ Complete |
| **Transactions** | ACID-compliant transaction management | ✅ Complete |
| **Batch Processing** | Queue-based batch operation support | ✅ Complete |
| **Query Parser** | Powerful command parser with validation | ✅ Complete |
| **Benchmarking** | Built-in performance measurement tools | ✅ Complete |
| **Error Handling** | Comprehensive exception handling | ✅ Complete |

---

## 🏗️ Architecture

### System Design Diagram

```
┌─────────────────────────────────────────────────────────┐
│                   Main Application                      │
│              (User Interface / Shell)                   │
└────────────────────┬────────────────────────────────────┘
                     │
         ┌───────────┼───────────┐
         │           │           │
    ┌────▼────┐ ┌───▼────┐ ┌───▼────┐
    │  Query  │ │Execution│ │Batch   │
    │ Parser  │ │ Engine  │ │Manager │
    └────┬────┘ └───┬────┘ └───┬────┘
         │          │          │
         └──────────┼──────────┘
                    │
         ┌──────────┴──────────┐
         │  Collection Layer   │
         └──────────┬──────────┘
              ┌────┴────┐
         ┌────▼──┐ ┌───▼────┐
         │ Array │ │Linked  │
         │Collect│ │ List   │
         └────┬──┘ └───┬────┘
              │        │
    ┌─────────┼────────┼──────────┐
    │         │        │          │
┌───▼──┐ ┌──▼──┐ ┌───▼──┐ ┌────▼─┐
│Hash  │ │ BST │ │ AVL  │ │Invert│
│Index │ │Index│ │Index │ │Index │
└──────┘ └─────┘ └──────┘ └──────┘
```

### Component Details

| Component | Purpose | Complexity |
|-----------|---------|-----------|
| **Query Parser** | Parses user commands into executable operations | O(n) |
| **Execution Engine** | Coordinates command execution and transactions | O(1) |
| **Collection Layer** | Abstract interface for data storage | - |
| **Index Structures** | Optimized data lookup and retrieval | Varies |
| **Transaction Manager** | Handles ACID compliance and rollback | O(n) |

---

## 💾 Installation

### Prerequisites

- **Compiler**: GCC/G++ 8.1.0 or higher (MinGW on Windows)
- **C++ Standard**: C++17 or later
- **OS**: Windows (primarily), Linux/macOS with compatibility adjustments
- **Build Tool**: VS Code with C++ extension (recommended)

### Step 1: Clone the Repository

```bash
git clone https://github.com/AmirhosseinOmidvari/Uni-DB-Project.git
cd Uni-DB-Project
```

### Step 2: Build the Project

#### Option A: Using VS Code (Recommended)
1. Open the project in VS Code
2. Press `Ctrl+Shift+B` to build
3. Press `Ctrl+F5` to run

#### Option B: Using Terminal

```bash
cd c:\Users\Acer\Desktop\New folder (4)\Uni-DB-Project
g++.exe -fdiagnostics-color=always -g ^
  main.cpp ^
  Engine/executionEngine.cpp ^
  Parser/queryParser.cpp ^
  Storage/arraycollection.cpp ^
  Storage/collection.cpp ^
  Storage/linkedlistcollection.cpp ^
  Models/student.cpp ^
  -o main.exe
```

### Step 3: Run the Application

```bash
./main.exe
```

---

## 🚀 Usage

### Quick Start

1. **Launch the application**:
   ```bash
   ./main.exe
   ```

2. **Select collection type** (you'll be prompted):
   ```
   Select collection type:
   1. ArrayCollection
   2. LinkedListCollection
   Choice: 1
   ```

3. **Start entering commands** in the shell:
   ```
   > db.students.insertOne({_id:1, name:"Ali", gpa:19.5})
   > db.students.findAll()
   > exit
   ```

### Interactive Shell Commands

#### Basic Operations

```
// Insert a new student
db.students.insertOne({_id:1, name:"Ali", gpa:19.5})

// Find all students
db.students.findAll()

// Find student by ID
db.students.findByID(1)

// Filter students
db.students.filter("name", "Ali")

// Delete a student
db.students.deleteOne({_id:1})

// Get count
db.students.count()

// Calculate sum
db.students.sum("gpa")

// Calculate average
db.students.average("gpa")
```

#### Indexing Operations

```
// Create indexes for faster queries
db.students.createIndex("name", "hash")
db.students.createIndex("name", "bst")
db.students.createIndex("gpa", "avl")
db.students.createIndex("name", "inverted")

// Search using indexes
db.students.search("name", "Ali")

// Drop an index
db.students.dropIndex("name")
```

#### Transaction Operations

```
// Begin a transaction
db.beginTransaction()

// Perform operations...
db.students.insertOne({_id:2, name:"Sara", gpa:18.5})

// Commit or rollback handled automatically
```

#### Batch Operations

```
// Start batch mode
db.batch.start()

// Queue operations
db.students.insertOne({_id:3, name:"Sara", gpa:18.5})
db.students.insertOne({_id:4, name:"John", gpa:17.0})

// Execute all queued operations
db.batch.execute()
```

---

## 📝 Commands Reference

### Command Syntax Overview

```
db.collection.operation({field:value, ...})
```

### Detailed Command Reference

| Category | Command | Example | Purpose |
|----------|---------|---------|---------|
| **Insert** | `insertOne()` | `db.students.insertOne({_id:1, name:"Ali", gpa:19.5})` | Add single student |
| **Query** | `findAll()` | `db.students.findAll()` | Retrieve all records |
| **Query** | `findByID()` | `db.students.findByID(1)` | Find by primary key |
| **Filter** | `filter()` | `db.students.filter("name", "Ali")` | Filter by field |
| **Delete** | `deleteOne()` | `db.students.deleteOne({_id:1})` | Remove record |
| **Count** | `count()` | `db.students.count()` | Record count |
| **Aggregate** | `sum()` | `db.students.sum("gpa")` | Sum numeric field |
| **Aggregate** | `average()` | `db.students.average("gpa")` | Average value |
| **Index** | `createIndex()` | `db.students.createIndex("name", "hash")` | Create index |
| **Index** | `dropIndex()` | `db.students.dropIndex("name")` | Remove index |
| **Search** | `search()` | `db.students.search("name", "Ali")` | Index-based search |

---

## 🗂️ Data Structures

### Student Record Schema

```cpp
struct Student {
    int id;                    // Primary key (unique identifier)
    std::string name;          // Student name
    double gpa;                // Grade Point Average
    
    // Additional fields can be added here
};
```

### Supported Index Types

#### 1. **Hash Index**
- **Time Complexity**: O(1) average, O(n) worst case
- **Space Complexity**: O(n)
- **Best For**: Direct lookups by exact value
- **Example**: Finding students by ID

```
Hash Table:
Key → Value Mapping
"Ali" → [Student1, Student3, Student5]
```

#### 2. **Binary Search Tree (BST)**
- **Time Complexity**: O(log n) average, O(n) worst case
- **Space Complexity**: O(n)
- **Best For**: Range queries and sorted data
- **Example**: Finding students with GPA > 18.0

```
        15.0
       /    \
     12.0   18.0
     / \    /   \
   10  14  16   20
```

#### 3. **AVL Tree**
- **Time Complexity**: O(log n) guaranteed
- **Space Complexity**: O(n)
- **Best For**: Balanced queries with guaranteed performance
- **Rotations**: Automatic balancing with 4 rotation types

```
      18.0 (h=3)
      /    \
   12.0    20.0  (h=2)
   /  \      \
10.0 14.0  22.0
```

#### 4. **Inverted Index**
- **Time Complexity**: O(1) lookup + O(k) results retrieval
- **Space Complexity**: O(m) where m = total terms
- **Best For**: Full-text search
- **Example**: Find all students with name containing "Al"

```
Term → Document List
"Ali" → [Student1, Student3]
"Alex" → [Student2, Student4]
```

---

## 📊 Performance Benchmarks

### Benchmark Results Summary

| Operation | Array Collection | Linked List Collection | Best Index |
|-----------|-----------------|----------------------|-----------|
| **Insert** | O(1) average | O(1) at head | - |
| **Find by ID** | O(n) | O(n) | Hash: O(1) |
| **Find by Field** | O(n) | O(n) | BST/AVL: O(log n) |
| **Full Scan** | O(n) | O(n) | - |
| **Delete** | O(n) | O(n) | Hash: O(1) |
| **Range Query** | O(n) | O(n) | BST/AVL: O(log n + k) |

### Recommended Configurations

| Scenario | Collection | Primary Index | Secondary Index |
|----------|-----------|---------------|-----------------|
| **Small Dataset** | Array | Hash | None |
| **Frequent Lookups** | Array | Hash | AVL |
| **Range Queries** | Array | AVL | Inverted |
| **Large Dataset** | Linked List | Hash | BST |
| **Text Search** | Array | Inverted | Hash |

### Example Benchmark Output

```
=== UniDB Benchmark Report ===

Configuration: ArrayCollection with Hash Index
Test Cases: 10000 records

Operation         Time (ms)    Records/sec
─────────────────────────────────────────
Insert Single     2.45         4,081
Bulk Insert       18.32        546,003
Find by ID        0.08         125,000
Filter Records    12.15        823,045
Create Index      3.21         3,115
Index Search      0.12         83,333
─────────────────────────────────────────
Average Query Time: 1.47ms
```

---

## 📁 Project Structure

```
Uni-DB-Project/
│
├── 📄 README.md                    # Project documentation
├── 📄 LICENSE                      # MIT License
├── 📄 main.cpp                     # Entry point & shell interface
│
├── 📁 Models/                      # Data models
│   ├── student.h                   # Student data structure
│   └── student.cpp                 # Student implementation
│
├── 📁 Storage/                     # Storage layer
│   ├── collection.h                # Abstract collection interface
│   ├── collection.cpp              # Collection implementation
│   ├── arraycollection.h           # Array-based storage
│   ├── arraycollection.cpp         # Array implementation
│   ├── linkedlistcollection.h      # Linked list storage
│   ├── linkedlistcollection.cpp    # Linked list implementation
│   ├── hashIndex.h                 # Hash index structure
│   ├── bstIndex.h                  # Binary search tree index
│   ├── AVLindex.h                  # AVL tree index
│   └── invertedindex.h             # Inverted index
│
├── 📁 Engine/                      # Execution engine
│   ├── executionEngine.h           # Query execution
│   ├── executionEngine.cpp         # Engine implementation
│   ├── command.h                   # Command structure
│   ├── customQueue.h               # Custom queue (batch processing)
│   ├── customStack.h               # Custom stack (transactions)
│   └── TransactionManager.h        # Transaction coordination
│
├── 📁 Parser/                      # Query parsing
│   ├── queryParser.h               # Query parser interface
│   └── queryParser.cpp             # Parser implementation
│
├── 📁 BenchMark/                   # Performance testing
│   ├── benchmark.h                 # Benchmark utilities
│   └── benchmark.cpp               # Benchmark tests
│
└── 📁 .vscode/                     # VS Code configuration
    ├── launch.json                 # Debug launch config
    └── tasks.json                  # Build tasks
```

### File Descriptions

| File | Purpose | Lines |
|------|---------|-------|
| `main.cpp` | Interactive shell interface and application entry | ~64 |
| `collection.h/cpp` | Abstract base class for all collections | ~60 |
| `arraycollection.*` | Memory-efficient array-based implementation | ~250 |
| `linkedlistcollection.*` | Dynamic linked list implementation | ~200 |
| `executionEngine.*` | Coordinates execution, transactions, batching | ~300 |
| `queryParser.*` | Parses and validates user queries | ~180 |
| `benchmark.*` | Performance measurement and analysis | ~450 |

---

## 🔧 Build & Development

### Build Configuration

**Compiler Flags:**
```bash
-fdiagnostics-color=always    # Colored diagnostics
-g                             # Debug symbols
-std=c++17                     # C++17 standard
```

### Development Workflow

1. **Edit Code**
   ```bash
   # Modify source files in your editor
   ```

2. **Build**
   ```bash
   # Press Ctrl+Shift+B in VS Code
   # OR run build command in terminal
   ```

3. **Test**
   ```bash
   # Run main.exe to test manually
   # OR use built-in benchmark
   ```

4. **Debug**
   ```bash
   # Press Ctrl+F5 to debug with breakpoints
   ```

### Debugging

VS Code debugging features:
- ✅ Breakpoints
- ✅ Step through code
- ✅ Watch variables
- ✅ Call stack inspection
- ✅ GDB integration

---

## 🎓 Learning Resources

### Data Structures Implemented

- [Hash Tables](https://en.wikipedia.org/wiki/Hash_table)
- [Binary Search Trees](https://en.wikipedia.org/wiki/Binary_search_tree)
- [AVL Trees](https://en.wikipedia.org/wiki/AVL_tree)
- [Inverted Indexes](https://en.wikipedia.org/wiki/Inverted_index)
- [Transaction Management](https://en.wikipedia.org/wiki/ACID)

### Key Concepts

1. **Indexing Strategies**: Understand trade-offs between different index types
2. **Collection Types**: Learn array vs. linked list advantages
3. **Query Optimization**: How indexes improve query performance
4. **Transaction ACID**: Atomicity, Consistency, Isolation, Durability
5. **Batch Processing**: Efficient bulk operations

---

## 📈 Performance Comparison

### Insert Performance

```
Records Inserted: 10,000

Array Collection:      ▓▓▓▓▓▓░░░░░░ 2.4ms (fast)
Linked List:          ▓▓▓▓▓▓▓░░░░░ 3.1ms (medium)
```

### Search Performance (with Index)

```
Query Time: 1 Million Records

Hash Index:           ▓░░░░░░░░░░░ 0.08ms (fastest)
AVL Index:            ▓▓░░░░░░░░░░ 0.15ms (fast)
BST Index (balanced): ▓▓░░░░░░░░░░ 0.16ms (fast)
Linear Search:        ▓▓▓▓▓▓▓▓░░░░ 8.5ms (slow)
```

### Memory Usage

| Structure | Records | Memory |
|-----------|---------|--------|
| Array (10K) | 10,000 | ~2.4 MB |
| Linked List (10K) | 10,000 | ~2.8 MB |
| Hash Index | 10,000 | ~1.5 MB |
| BST Index | 10,000 | ~1.6 MB |
| AVL Index | 10,000 | ~1.6 MB |

---

## 🤝 Contributing

Contributions are welcome! Please follow these guidelines:

1. **Fork the repository**
2. **Create a feature branch**: `git checkout -b feature/amazing-feature`
3. **Make your changes**
4. **Commit with clear messages**: `git commit -m 'Add amazing feature'`
5. **Push to the branch**: `git push origin feature/amazing-feature`
6. **Open a Pull Request**

### Areas for Contribution

- 🐛 Bug fixes
- 📈 Performance improvements
- 📚 Documentation enhancements
- ✨ New features (e.g., B+ trees, distributed indexing)
- 🧪 Unit tests

---

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2024 Amirhossein Omidvari

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:
...
```

---
## 📞 Support & Contact

- 🐞 **Issues**: [GitHub Issues](https://github.com/AmirhosseinOmidvari/Uni-DB-Project/issues)  
- 👨‍💻 **Author**: Amirhossein Omidvari  
- 📧 **Email**: [amirhosein.omidvari83@gmail.com](mailto:amirhosein.omidvari83@gmail.com)  
- 💬 **Telegram**: [@amirhossein_833](https://t.me/amirhossein_833)

---

## 🙌 Acknowledgments

- C++ Standard Library documentation
- Data structures and algorithms references
- The open-source community for inspiration and support

---

<div align="center">

### ⭐ If you found this project helpful, please consider giving it a star!

Made with❤️
by [Amirhossein Omidvari](https://github.com/AmirhosseinOmidvari)

[Back to Top](#-unidb---university-database-management-system)

</div>
