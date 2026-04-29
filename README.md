# Smart AI-Powered Library Management System

A clean, menu-driven C++17 console application for managing a library with persistent storage, role-based access, fine tracking, and lightweight AI-style recommendations. It is built to feel practical, polished, and easy to demo in an interview or class presentation.

## Why This Project Stands Out

- Built with modern C++17 and a modular OOP structure.
- Uses persistent text files, so data survives across runs.
- Separates librarian and student workflows clearly.
- Includes recommendations, popularity insights, and borrowing analytics.
- Kept intentionally simple at the UI level, but strong in architecture.

## Feature Overview

### Librarian Workspace

- Add, update, and delete books.
- Search books by title, author, genre, or ISBN.
- Register and update students.
- Issue and return books.
- Track overdue fines and mark payments.
- View analytics for borrowing, readers, and genres.

### Student Workspace

- Search the catalog and browse all books.
- View current borrowed books.
- Review borrowing history.
- See pending fine totals.
- Get recommendations based on borrowing patterns.

### Smart Behavior

- Personalized recommendations from borrowing history.
- Popular books ranked by total borrow count.
- Trending genres based on recent activity.
- Clear validation messages for login and registration.

## Current Login Rules

### Librarian Login

- Username format follows the admin pattern used in the app.
- Password is the librarian/admin password used by the system.

### Student Login

- Email is required.
- Username must match the email local part.
- Password must be exactly 5 digits.
- Student login accepts any matching username and does not rely on a separate username suggestion flow.

## Project Structure

```text
project code/
|-- include/
|   |-- AdminAuthStore.h
|   |-- AuthManager.h
|   |-- Book.h
|   |-- DataStore.h
|   |-- DateUtils.h
|   |-- InputUtils.h
|   |-- Librarian.h
|   |-- Library.h
|   |-- RecommendationEngine.h
|   |-- Student.h
|   |-- StudentAuthStore.h
|   |-- Transaction.h
|   `-- User.h
|-- src/
|   |-- AdminAuthStore.cpp
|   |-- AuthManager.cpp
|   |-- Book.cpp
|   |-- DataStore.cpp
|   |-- DateUtils.cpp
|   |-- InputUtils.cpp
|   |-- Librarian.cpp
|   |-- Library.cpp
|   |-- RecommendationEngine.cpp
|   |-- Student.cpp
|   |-- StudentAuthStore.cpp
|   |-- Transaction.cpp
|   |-- User.cpp
|   `-- main.cpp
|-- data/
|   |-- admins.txt
|   |-- books.txt
|   |-- librarians.txt
|   |-- student_auth.txt
|   |-- students.txt
|   `-- transactions.txt
|-- library_management_system.cpp
|-- run_library.bat
`-- README.md
```

## Architecture Snapshot

```text
User
├── Student
└── Librarian

Library
├── book management
├── student management
├── borrowing and fines
├── analytics
└── recommendation engine

DataStore
├── load data files
└── save data files

AuthManager
├── login handling
├── registration handling
└── validation rules
```

## OOP Concepts Used

- Encapsulation: entity state is kept private and controlled through methods.
- Inheritance: `Student` and `Librarian` extend the abstract `User` class.
- Polymorphism: role behavior is decided at runtime through virtual functions.
- Abstraction: `Library`, `DataStore`, and `AuthManager` hide lower-level details.
- Composition: the `Library` class owns and coordinates books, users, and transactions.

## Data Flow

1. The app starts and loads saved records from the `data/` folder.
2. The user chooses librarian login or student login.
3. The corresponding role menu is shown.
4. Changes are saved back to text files when the app exits or the user saves.

## Data File Formats

Each record is stored as a single `|` separated line.

- `books.txt`: `id|title|author|genre|isbn|totalCopies|availableCopies|borrowCount`
- `students.txt`: `id|name|password|department|currentBookIdsCSV|historyBookIdsCSV|pendingFine`
- `librarians.txt`: `id|name|password|employeeCode`
- `transactions.txt`: `id|studentId|bookId|issueDate|dueDate|returnDate|fineAmount|finePaid`
- `student_auth.txt`: `username|email`
- `admins.txt`: `username|password`

## How To Run

### Windows

Run the provided batch file from the project root:

```bat
run_library.bat
```

Or build manually with MinGW:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o smart_library.exe
smart_library.exe
```

### Linux or macOS

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o smart_library
./smart_library
```

## Demo Credentials

### Librarian

- Username: `Admin_01`
- Password: `12345`

### Students

- Username: `Ali_01`, Password: `12345`
- Username: `Sara_02`, Password: `67890`

## Quality Notes

- Input validation is handled centrally in the authentication and input helpers.
- The code is split into focused source and header files.
- The project uses a persistence-first design, so user changes are not lost between runs.
- The legacy `library_management_system.cpp` file is kept as a reference and is not part of the current build path.

## Build Output

The main build target is `smart_library.exe` on Windows and `smart_library` on Unix-like systems.

## Short Summary

This project combines classic library management features with clean object-oriented design, file-based persistence, and a small recommendation engine. It is practical enough to use, structured enough to explain, and polished enough to present.
