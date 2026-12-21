# Word Cache

**Course:** CSCI 4210 – Operating Systems  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2025  
**Language:** C

## Overview

A hash-based word caching program that processes text
files, tokenizes words, and manages dynamically allocated
cache entries using low-level POSIX system calls.

## Features

- Text file processing using POSIX system calls
- Dynamic word tokenization
- Hash-based cache indexing
- Case-insensitive word storage
- Cache collision handling
- Dynamic memory allocation and reallocation
- Multiple input file processing
- Cache operation reporting and visualization

## Program Structure

- `hw1.c` – Main program, hashing, and cache management.
- `hw1.h` – Word tokenization functions.
- `test_tokenize.c` – Tokenization test program.
- `lion.txt` – Small sample input.
- `legend.txt` – Large sample input.

## Concepts Demonstrated

- POSIX system calls
- File descriptors
- Pointer arithmetic
- Dynamic memory allocation
- Manual memory management
- Hash functions
- Cache management
- String manipulation

## Compilation

    gcc -std=gnu11 hw1.c -o HW1

## Usage

    ./HW1 10 lion.txt

To process multiple files:

    ./HW1 10 lion.txt legend.txt

The first argument specifies the cache size. The program
reports allocation operations and displays the final
contents of the cache.

## Tokenization Test

    gcc -std=gnu11 test_tokenize.c -o test_tokenize
    ./test_tokenize
