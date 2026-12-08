# College Admission Management System (C)

A menu-driven application that manages student admission records using a **singly linked list** and processes admission applications using a **queue (FIFO)**.

## Features
- Add student application
- Display all registered students
- Enqueue an application for processing
- Process the next application in first-in, first-out order
- Search for a student by application number

## Data structures
- **Linked list:** stores student records dynamically.
- **Queue:** maintains the order in which applications are processed.

## Compile and run
```bash
gcc college_admission.c -o admission
./admission
```
On Windows, run `admission.exe` after compiling.

## Notes
This is an educational console project. It uses in-memory data; records are cleared when the program exits.
