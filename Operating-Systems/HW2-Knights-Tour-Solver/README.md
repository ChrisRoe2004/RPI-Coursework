# Knight's Tour Solver

**Course:** CSCI 4210 – Operating Systems  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2025  
**Language:** C

## Overview

A process-based solver for the knight's tour problem
that uses recursive search, process creation, and shared
memory to explore possible knight movements across a
configurable chessboard.

## Features

- Configurable rectangular chessboard dimensions
- Configurable starting coordinates
- Recursive knight's tour exploration
- Process creation at branching search paths
- Shared memory for tracking search results
- Detection of completed tours and dead ends
- Tracking of the longest partial tour
- Process-specific diagnostic output
- Optional quiet execution mode

## Program Structure

- `hw2.c` – Knight's tour search, process management,
  shared memory allocation, input validation, and
  dynamic board management.

## Concepts Demonstrated

- Process creation using fork()
- Parent-child process synchronization
- System V shared memory
- Interprocess communication
- Recursive search algorithms
- Backtracking
- Dynamic memory allocation
- Pointer arithmetic
- Manual resource management
- POSIX system calls

## Compilation

Requires GCC and a Linux or compatible Unix environment.

    gcc -Wall -Wextra hw2.c -o hw2.out

To compile with reduced diagnostic output:

    gcc -Wall -Wextra -DQUIET hw2.c -o hw2.out

## Usage

    ./hw2.out <m> <n> <r> <c>

Arguments:

- `m` – Number of rows.
- `n` – Number of columns.
- `r` – Starting row.
- `c` – Starting column.

Board dimensions must be greater than two.
Starting coordinates are zero-indexed.

Example:

    ./hw2.out 3 4 1 0

The program explores possible knight movements and
reports the completed tours or the maximum number
of squares visited if no complete tour is found.
