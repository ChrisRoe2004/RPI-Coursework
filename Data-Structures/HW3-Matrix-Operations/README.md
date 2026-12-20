# Matrix Operations

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A dynamically allocated matrix class implemented in C++,
supporting mathematical operations, matrix manipulation,
and manual memory management.

## Features

- Dynamic two-dimensional matrix allocation
- Matrix addition and subtraction
- Scalar multiplication
- Matrix transposition
- Row swapping and extraction
- Column extraction
- Matrix quadrant partitioning
- Matrix comparison and assignment
- Matrix resizing implemented as extra credit

## Program Structure

- `Matrix.cpp` – Matrix class implementation.
- `Matrix.h` – Matrix class declaration.
- `matrix_main.cpp` – Instructor-provided testing
  framework with additional student-written tests.

## Concepts Demonstrated

- Object-oriented programming
- Dynamic memory allocation
- Pointer manipulation
- Deep copying
- Constructors and destructors
- Operator overloading
- The Rule of Three
- Computational complexity
- Assertion-based testing
- Linear algebra

## Compilation

    g++ -std=c++11 Matrix.cpp matrix_main.cpp -o matrix

## Usage

    ./matrix

The executable runs the included test suites,
including batch allocation tests, Gauss-Jordan
elimination, and matrix resizing tests.
