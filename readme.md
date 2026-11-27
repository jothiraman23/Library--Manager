# Object-Oriented Library Manager

## Project Overview
The Object-Oriented Library Manager is a C++ console-based application designed to manage library operations using object-oriented programming concepts.

It allows users to manage books, register members, issue and return books, search records, and check book availability.

## Features
1. Add new books.
2. Register new members.
3. View all books.
4. Search books by ID or title.
5. Check book availability.
6. Issue books to members.
7. Return borrowed books.
8. View borrowing records.
9. Save and load records using CSV files.

## Technologies Used
- Programming Language: C++
- IDE: Visual Studio Code
- Compiler: GCC (MSYS2)
- Data Storage: CSV files

## Object-Oriented Concepts
- Classes and Objects
- Encapsulation
- Constructors
- Member functions
- Collections using vectors
- File handling

## Project Structure
```text
Library Manager/
├── main.cpp
├── book.h
├── book.cpp
├── member.h
├── member.cpp
├── loan.h
├── loan.cpp
├── librarymanager.h
├── librarymanager.cpp
├── readme.md
└── data/
    ├── books.csv
    ├── members.csv
    └── loans.csv
```

## How to Compile
Open the terminal in the project folder and run:

```bash
g++ main.cpp book.cpp member.cpp loan.cpp librarymanager.cpp -o LibraryManager.exe
```

## How to Run

```bash
./LibraryManager.exe
```

Select an option from the menu and follow the instructions.

## Data Persistence
The application stores book, member, and loan records in CSV files. Records are loaded when the application starts and saved when data is updated.

## Testing
The application was tested for:
- Adding and displaying books
- Registering members
- Searching for books
- Checking availability
- Issuing and returning books
- Viewing borrowing records
- Saving and reloading records after restarting

## Author
Internship Project – C++ Programming  
Task 2: Object-Oriented Library Manager