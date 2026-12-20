# Train Logistics

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A railway logistics simulation using doubly linked
lists to represent, analyze, assemble, and separate
trains under operational constraints.

## Features

- Dynamic train assembly and disassembly
- Train weight and operating speed calculations
- Passenger accessibility to dining cars
- Engine and sleeping car proximity analysis
- Freight allocation under speed and length constraints
- Train separation and load balancing
- ASCII visualization of train configurations
- Deterministic and randomized testing

## Program Structure

- `traincar.cpp` – Train manipulation and logistics
  algorithms.
- `traincar_prototypes.h` – Function declarations.
- `traincar.h` – Instructor-provided TrainCar node class.
- `main.cpp` – Testing and visualization framework.
- `mtrand.cpp` / `mtrand.h` – Provided Mersenne Twister
  pseudorandom number generator.

## Concepts Demonstrated

- Doubly linked lists
- Pointer manipulation
- Dynamic memory allocation
- Manual memory management
- Data structure traversal
- Greedy algorithms
- Constraint-based problem-solving
- Computational modeling
- Assertion-based testing

## Compilation

    g++ -std=c++11 main.cpp traincar.cpp mtrand.cpp -o HW5

## Usage

    ./HW5

The program automatically executes train analysis,
freight allocation, and train separation tests.
