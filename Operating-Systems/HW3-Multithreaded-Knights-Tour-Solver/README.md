# Multithreaded Knight's Tour Solver

**Course:** CSCI 4210 – Operating Systems  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2025  
**Language:** C

## Overview

A multithreaded implementation of the knight's tour
problem that uses POSIX threads, recursive search,
and mutex synchronization to explore possible knight
movements across a configurable chessboard.

## Features

- Configurable chessboard dimensions
- Configurable starting coordinates
- Multithreaded knight's tour exploration
- Open and closed tour classification
- Dead-end detection
- Thread-safe search result tracking
- Independent board states for search branches
- Sequential and parallel execution modes
- Optional quiet execution mode

## Program Structure

- `hw3.c` – Knight's tour algorithms, thread creation,
  synchronization, and board management.
- `hw3-main.c` – Course-provided entry point and
  global variable initialization.

## Concepts Demonstrated

- POSIX threads
- Concurrent programming
- Mutex synchronization
- Thread creation and joining
- Race condition prevention
- Shared state management
- Recursive search algorithms
- Dynamic memory allocation
- Pointer manipulation
- Manual resource management

## Compilation

    gcc -Wall -Werror -pthread hw3-main.c hw3.c -o hw3.out

Sequential mode:

    gcc -Wall -Werror -pthread -DNO_PARALLEL hw3-main.c hw3.c -o hw3.out

Quiet mode:

    gcc -Wall -Werror -pthread -DQUIET hw3-main.c hw3.c -o hw3.out

## Usage

    ./hw3.out <m> <n> <r> <c>

- `m` – Number of rows.
- `n` – Number of columns.
- `r` – Starting row.
- `c` – Starting column.

Example:

    ./hw3.out 3 4 1 0

The program explores possible knight movements using
multiple threads and tracks completed tours and the
maximum number of squares visited.
