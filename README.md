# Student Management System

A console-based Student Management System written in C++ that manages student records using file handling and menu-driven operations.

## Features

- Add new student records
- Display all students
- Search student by ID
- Update existing student details
- Delete a student record
- Display students ranked by GPA
- Persistent data storage using a local file (`students.dat`)

## How to Compile

**Using g++ (MinGW / Linux / macOS):**
```bash
g++ -std=c++17 -Wall -o student_management student_management.cpp
```

**Using MSVC (Windows):**
```bash
cl /EHsc /std:c++17 student_management.cpp
```

## How to Run

```bash
./student_management        # Linux / macOS
student_management.exe      # Windows
```

## Menu Options

| Option | Action |
|--------|--------|
| 1 | Add Student |
| 2 | Display All Students |
| 3 | Search Student by ID |
| 4 | Update Student |
| 5 | Delete Student |
| 6 | Display Students by GPA |
| 0 | Exit |

## Data Storage

Student records are saved in `students.dat` in the same directory as the executable. The file is created automatically on first use.

## Student Record Fields

- **ID** – Auto-generated unique identifier
- **Name** – Full name
- **Age** – Age (5–120)
- **Course** – Enrolled course
- **GPA** – Grade Point Average (0.0–4.0)
