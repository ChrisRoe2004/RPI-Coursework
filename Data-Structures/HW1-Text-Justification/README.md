# Text Justification

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A command-line text formatting program that processes
input documents and generates formatted output using
configurable line widths and alignment modes.

## Program

### HW1.cpp

- Left-aligned text formatting
- Right-aligned text formatting
- Full text justification
- Automatic word wrapping and hyphenation
- Configurable line widths
- ASCII border generation
- Triangular and trapezoidal text layouts
  implemented as extra-credit features

## Supporting Files

- `example.txt` – Basic text formatting input.
- `gettysburg_address.txt` – Longer text document.
- `long_word.txt` – Hyphenation test document.
- `example_4_triangle.txt` – Example triangular output.
- `gettysburg_address_10_trapezoid.txt` – Example
  trapezoidal output.

## Concepts Demonstrated

- C++ Standard Template Library (STL)
- Vectors and string manipulation
- File input and output
- Command-line arguments
- Text formatting algorithms
- Dynamic spacing calculations
- Modular programming

## Compilation

    g++ -std=c++11 HW1.cpp -o HW1

## Usage

    ./HW1 input.txt output.txt width mode

Available formatting modes:

- `flush_left`
- `flush_right`
- `full_justify`
- `triangle`
- `trapezoid`

Example:

    ./HW1 example.txt output.txt 16 full_justify
