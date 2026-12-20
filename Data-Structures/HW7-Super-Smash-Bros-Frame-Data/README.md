# Super Smash Bros. Frame Data

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A command-line database application for querying
and analyzing character attack frame data from
Super Smash Bros. Ultimate using associative
data structures.

## Features

- Character-specific frame data queries
- Individual and complete move lookups
- Fastest and slowest attack rankings
- Exact frame count searches
- Alphabetical tie-breaking
- Invalid character and move detection
- Formatted query results

## Program Structure

- `main.cpp` – Database construction, query
  processing, rankings, and output generation.
- `fighter.cpp` – Fighter class implementation.
- `fighter.h` – Fighter class declaration.

## Supporting Files

- `large_ult_frame_data.txt` – Full supplied
  character database.
- `mini_ult_frame_data.txt` – Smaller character
  database for testing.
- `queries1_large.txt`
- `queries1_mini.txt`
- `queries2_large.txt`
- `queries2_mini.txt`

The query files provide different combinations
of searches, rankings, and validation tests.

## Concepts Demonstrated

- STL maps and sets
- Nested associative containers
- Database indexing
- Object-oriented programming
- Ordered data retrieval
- Forward and reverse iterators
- Multi-criteria sorting
- Computational complexity
- File input and output

## Compilation

    g++ -std=c++11 main.cpp fighter.cpp -o HW7

## Usage

    ./HW7 database.txt queries.txt output.txt

Available query commands:

- `-q character move` – Retrieve frame data.
- `-q character all` – Retrieve all move data.
- `-f move count` – Retrieve the fastest attacks.
- `-s move count` – Retrieve the slowest attacks.
- `-d move frames` – Find matching frame counts.

Example:

    ./HW7 large_ult_frame_data.txt queries1_large.txt output.txt
