# B+ Tree

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A templated B+ tree implementation supporting
ordered data storage, key insertion, searching,
automatic node splitting, and tree visualization.

## Features

- Generic data type support
- Configurable tree degree
- Automatic leaf and internal node splitting
- Hierarchical key searching
- Dynamic tree growth
- Parent-child relationship management
- Deep copying and assignment
- Automatic memory deallocation
- Breadth-first tree visualization
- Sideways tree visualization

## Program Structure

- `BPlusTree.h` – B+ tree and node class
  declarations and implementations.
- `hw8_test.cpp` – Testing framework for tree
  operations, templates, copying, and visualization.

## Concepts Demonstrated

- B+ trees
- Balanced search trees
- C++ templates
- Generic programming
- Recursive algorithms
- Binary search
- Breadth-first traversal
- Dynamic memory allocation
- Pointer manipulation
- Operator overloading
- The Rule of Three
- Assertion-based testing

## Compilation

    g++ -std=c++11 hw8_test.cpp -o HW8

## Usage

    ./HW8 output.txt

The program automatically executes the included
test suites and writes tree visualizations and
test completion results to the output file.
