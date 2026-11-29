# CAR DEALERSHIP MANAGEMENT SYSTEM

### Beyond Inventory. Engineered for Control.

---

![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus)
![Architecture](https://img.shields.io/badge/Architecture-OOP-111827?style=for-the-badge)
![Data Structures](https://img.shields.io/badge/Data%20Structures-3-007ACC?style=for-the-badge)
![Persistence](https://img.shields.io/badge/Storage-Persistent-00875A?style=for-the-badge)
![Interface](https://img.shields.io/badge/Interface-CLI-black?style=for-the-badge)

> Every vehicle has an identity.
> Every transaction changes a state.
> Every algorithm serves a purpose.
>
> Where data structures meet real-world operations.

---

## 01 — Project Overview

The **Car Dealership Management System (CDMS)** is a C++ application that transforms fundamental computer science concepts into a practical automotive management solution.

Rather than treating vehicle management as a simple collection of records, CDMS integrates three complementary data structures into a unified architecture designed to manage inventory, accelerate vehicle retrieval, control sales transactions, and preserve operational data across sessions.

The project demonstrates how algorithmic thinking, object-oriented programming, and data persistence can work together to solve real-world business challenges.

---

## 02 — The Engineering Philosophy

**Organize. Locate. Transact. Restore. Preserve.**

Five principles define the system:

| Principle | Implementation |
| :--- | :--- |
| Organize | Structured vehicle inventory using a Linked List |
| Locate | ID-based retrieval using a Hash Table |
| Transact | Controlled vehicle sales |
| Restore | Reversible sales using a LIFO Stack |
| Preserve | Persistent storage through file handling |

Each structure has a distinct responsibility. Together, they form the operational foundation of the system.

---

## 03 — Core Capabilities

| ID | Operation | Description |
| :---: | :--- | :--- |
| 01 | Add Vehicle | Register a vehicle with a unique inventory ID |
| 02 | Edit Vehicle | Update existing vehicle information |
| 03 | Delete Vehicle | Remove a vehicle from the showroom |
| 04 | Display Inventory | Present all available vehicles |
| 05 | Search Vehicle | Retrieve vehicle information by ID |
| 06 | Sell Vehicle | Transfer a vehicle from inventory to sales history |
| 07 | Undo Sale | Reverse the latest sale and restore the vehicle |
| 08 | Save & Exit | Preserve inventory and sales records |

---

## 04 — System Architecture

```mermaid
flowchart TD
    U[User] --> CLI[Command-Line Interface]
    CLI --> D[Dealership Controller]

    D --> L[Linked List]
    D --> H[Hash Table]
    D --> S[Sales Stack]

    L --> I[Showroom Inventory]
    H --> R[Vehicle Retrieval]
    S --> T[Reversible Sales History]

    L --> C[(cars.txt)]
    S --> F[(sales.txt)]

    C -. Startup Restoration .-> D
    F -. Startup Restoration .-> D
```

The architecture separates inventory management, vehicle retrieval, transaction history, and persistent storage while coordinating them through a central Dealership class.

---

## 05 — Data Structure Intelligence

### Linked List — The Inventory Foundation

A manually implemented singly linked list maintains the showroom inventory.

- Dynamic memory allocation
- Vehicle insertion and removal
- Sequential inventory traversal
- Duplicate ID detection
- Memory deallocation through a destructor

### Hash Table — The Retrieval Engine

A custom Hash Table provides ID-based vehicle retrieval using modular hashing.

- 101 hash buckets
- Separate Chaining collision resolution
- Vehicle insertion, retrieval, updating, and removal
- Expected constant-time lookup under favorable conditions

Hash function:

```cpp
index = id % TABLE_SIZE;
```

### Stack — The Transaction Memory

An array-based Stack records completed sales using the Last-In, First-Out (LIFO) principle.

- Capacity of 1,000 sale records
- Push and pop operations
- Overflow and underflow checks
- Reversal of the most recent sale
- Duplicate ID conflict detection during restoration

---

## 06 — Vehicle Lifecycle

```mermaid
flowchart LR
    A[Vehicle Registration] --> B[Available Inventory]
    B --> C[Vehicle Sold]
    C --> D[Sales History]
    D -->|Undo Last Sale| B
    B --> E[Vehicle Deleted]
```

A vehicle is not merely stored within the system. It moves through a controlled lifecycle, with its state reflected across the relevant data structures.

---

## 07 — Persistent Data Layer

The system uses file-based storage to preserve records between program executions.

| File | Responsibility |
| :--- | :--- |
| cars.txt | Available showroom vehicles |
| sales.txt | Completed and not-yet-reversed sales |

Vehicle records are stored using a pipe-separated format:

```text
ID | Brand | Model | Year | Price
```

Example:

```text
101|Toyota|Camry|2025|125000
102|Ford|Mustang|2024|210000
103|BMW|M5|2025|450000
```

Data is automatically saved after successful inventory and sales operations and restored when the application starts.

---

## 08 — Algorithmic Complexity

| Operation | Data Structure | Time Complexity |
| :--- | :--- | :--- |
| Inventory Insertion | Linked List | O(n) |
| Inventory Search | Linked List | O(n) |
| Inventory Removal | Linked List | O(n) |
| Hash Search | Hash Table | Expected O(1), Worst O(n) |
| Hash Insertion | Hash Table | Expected O(1), Worst O(n) |
| Stack Push | Stack | O(1) |
| Stack Pop | Stack | O(1) |
| Inventory Display | Linked List | O(n) |

Complexities describe individual data structure operations. Complete dealership operations may also require inventory traversal and file serialization.

---

## 09 — Data Integrity & Operational Controls

The system implements several application-level safeguards:

- Duplicate inventory ID prevention
- Negative ID rejection during registration
- Empty brand and model validation
- Invalid year and negative price rejection
- Missing vehicle detection
- Hash collision handling
- Stack overflow and underflow protection
- Sale reversal conflict detection
- Skipping incomplete or unparseable stored records
- Synchronization of inventory and lookup records during normal operations

---

## 10 — Technology Stack

| Component | Technology |
| :--- | :--- |
| Programming Language | C++ |
| Programming Paradigm | Object-Oriented Programming |
| Data Structures | Linked List, Hash Table, Stack |
| Storage | Local File System |
| Interface | Command-Line Interface |
| Compiler | GNU G++ |
| Development Environment | Visual Studio Code |
| Version Control | Git & GitHub |

---

## 11 — Project Structure

```text
Car-Dealership-Management-System/
│
├── main.cpp       # Core application and data structures
├── README.md      # Technical documentation
│
├── cars.txt       # Generated inventory storage
└── sales.txt      # Generated sales history storage
```

The storage files are generated during program execution.

---

## 12 — Getting Started

### Requirements

- C++ compiler supporting C++11 or later
- Terminal or command prompt
- Visual Studio Code (optional)

### Clone the Repository

```bash
git clone https://github.com/abdulmalikAlmutairi/Car-Dealership-Management-System.git
```

### Navigate to the Project

```bash
cd Car-Dealership-Management-System
```

### Compile

```bash
g++ -std=c++11 main.cpp -o main.exe
```

### Run on Windows

```powershell
.\main.exe
```

---

## 13 — Application Interface

```text
========== CAR DEALERSHIP ==========

1. Add a car
2. Edit a car
3. Delete a car
4. Print all cars
5. Search for a car
6. Sell a car
7. Undo last sale
8. Exit

Enter your choice:
```

---

## 14 — Verification Scenarios

The following scenarios can be used to evaluate the system:

| Test | Expected Behavior |
| :--- | :--- |
| Register a valid vehicle | Vehicle added successfully |
| Register a duplicate ID | Registration rejected |
| Search an existing ID | Vehicle information displayed |
| Search a missing ID | Car not found |
| Edit vehicle information | Inventory and lookup records updated |
| Sell an available vehicle | Vehicle moved to sales history |
| Undo the latest sale | Vehicle restored to inventory |
| Undo an empty sales history | Operation rejected |
| Restart the application | Saved records restored |

---

## 15 — Future Engineering Roadmap

Potential improvements beyond the current implementation:

- Robust console input validation
- Validation of all imported vehicle records
- Dynamic Hash Table resizing
- Database integration
- Graphical User Interface
- Sales analytics and financial reporting
- Role-based access control
- Automated unit and integration testing
- Atomic file updates and recovery mechanisms

---

## 16 — Academic Purpose

Developed as a collaborative academic project to demonstrate the practical integration of:

- Data Structures and Algorithms
- Object-Oriented Programming
- Dynamic Memory Management
- Hashing and Collision Resolution
- File Handling and Data Persistence
- Transaction State Management
- Software Design and Team Collaboration

The project bridges the distance between theoretical knowledge and practical software engineering.

---

## 17 — Development Team

Designed and developed collaboratively by the project team.

**Shared knowledge. Collective engineering. One unified system.**

---

## Final Statement

A program can store information.

An engineered system understands how that information should be organized, retrieved, transformed, and preserved.

CDMS represents our application of that distinction.

---

<div align="center">

### CAR DEALERSHIP MANAGEMENT SYSTEM

**Built with Logic. Driven by Algorithms. Defined by Engineering.**

*From computer science principles to practical automotive management.*

</div>
