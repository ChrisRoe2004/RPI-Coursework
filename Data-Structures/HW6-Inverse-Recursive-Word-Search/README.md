# Inverse Recursive Word Search

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A recursive word search generator that constructs
letter grids satisfying specified dimensions,
required words, and forbidden words using
recursive backtracking and constraint validation.

## Features

- Configurable grid dimensions
- Recursive word placement
- Horizontal, vertical, and diagonal word placement
- Forward and backward word placement
- Required and forbidden word constraints
- Overlapping word placement
- Invalid search branch pruning
- Duplicate solution removal
- Single and exhaustive solution generation

## Program Structure

- `HW6.cpp` – Word search generation, recursive
  algorithms, constraint validation, and output.

## Supporting Files

- `puzzle1.txt` through `puzzle8.txt` – Input
  puzzles with varying dimensions, constraints,
  and complexity.

## Concepts Demonstrated

- Recursion
- Backtracking
- Constraint satisfaction
- Combinatorial search
- Search space pruning
- Multidimensional vectors
- String manipulation
- Searching and sorting algorithms
- Duplicate elimination
- File input and output

## Compilation

    g++ -std=c++11 -O2 HW6.cpp -o HW6

## Usage

    ./HW6 input.txt output.txt mode

Available modes:

- `one_solution`
- `all_solutions`

Example:

    ./HW6 puzzle1.txt output.txt all_solutions
