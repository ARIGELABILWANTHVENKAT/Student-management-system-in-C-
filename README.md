# Student Management System

A console-based Student Management System written in C++ that manages student records using file handling and a menu-driven interface.

## Features

- Add, update, delete and display student records
- Persistent storage in a text file (`students.txt`), so data survives between runs
- Menu-driven navigation
- Input validation (duplicate roll numbers, invalid numbers, CGPA range 0-10)

## Project Structure

```
student-management-system/
├── src/
│   └── main.cpp
├── .gitignore
├── LICENSE
├── Makefile
└── README.md
```

## Getting Started

### Prerequisites

A C++ compiler with C++11 support (e.g. `g++`).

### Build and Run

Using `make`:

```bash
make
./sms
```

Or compile directly:

```bash
g++ -std=c++11 -o sms src/main.cpp
./sms
```

On Windows, run `sms.exe` instead of `./sms`.

## Usage

```
===== Student Management System =====
1. Add Student
2. Display All Students
3. Update Student
4. Delete Student
5. Exit
```

Sample output of option 2:

```
Roll      Name                     Branch         CGPA
----------------------------------------------------------
101       Asha R                   CSE            9.10

Total records: 1
```

## Data Format

Records are stored one per line in `students.txt`:

```
roll|name|branch|cgpa
101|Asha R|CSE|9.1
```

The file is created automatically on first use and is ignored by Git.

## Concepts Used

- Structures (`struct`)
- File handling (`ifstream`, `ofstream`)
- Vectors and string streams
- Input validation
- Menu-driven programming

## License

Released under the [MIT License](LICENSE).
