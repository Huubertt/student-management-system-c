# Student Management System

## Description

This is a simple Student Management System written in C.  
The program allows the user to manage a list of students using a singly linked list.

The project supports adding, displaying, searching, editing, removing, sorting, saving and loading students from a text file.

## Features

- Add new students
- Display all students
- Search student by name
- Edit student data
- Remove student from the list
- Find the student with the highest average
- Sort students by average
- Show basic statistics
- Save students to a text file
- Load students from a text file
- Clear the entire student list

## Project structure

- `main.c` - contains the main menu and program control flow
- `student.h` - contains the `Student` structure and function declarations
- `student.c` - contains function definitions
- `students.txt` - stores student data in a text file
- `CMakeLists.txt` - contains project build configuration

## How to run

1. Open the project in CLion or another C IDE.
2. Make sure `main.c` and `student.c` are included in the build configuration.
3. Build the project using CMake.
4. Run the program.
5. Use the menu options to manage students.

## Technologies used

- C programming language
- CMake
- CLion
- Singly linked list
- Dynamic memory allocation
- File input/output

## What I learned

- How to create and manage a singly linked list in C
- How to use dynamic memory allocation with `malloc` and `free`
- How to work with structures and pointers
- How to save data to a text file
- How to load data from a text file
- How to split a C project into `.c` and `.h` files
- How to use function prototypes and header files
- How to organize a larger C program into smaller functions