# Tool Rental Management

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A command-line tool rental management system that
processes inventory records and customer transactions
to track equipment availability, active rentals,
and pending rental requests.

## Features

- Inventory management
- Customer rental and return processing
- Equipment availability tracking
- Pending rental request management
- Invalid transaction detection
- Customer and inventory sorting
- Formatted inventory and customer reports

## Program Structure

- `HW4.cpp` – Main program, transaction processing,
  and report generation.
- `Customer.cpp` / `Customer.h` – Customer records
  and transaction information.
- `Inventory.cpp` / `Inventory.h` – Equipment records
  and inventory management.
- `Waiting.cpp` / `Waiting.h` – Active and pending
  rental records.

## Supporting Files

- `customer_small.txt`
- `customer_medium.txt`
- `customer_large.txt`
- `inventory_small.txt`
- `inventory_medium.txt`
- `inventory_large.txt`

These datasets provide different inventory sizes
and transaction volumes for testing.

## Concepts Demonstrated

- Linked lists
- STL list containers and iterators
- Object-oriented programming
- Classes and encapsulation
- Transaction processing
- Searching and sorting algorithms
- Computational complexity
- File input and output
- Input validation

## Compilation

    g++ -std=c++11 HW4.cpp Customer.cpp Inventory.cpp Waiting.cpp -o HW4

## Usage

    ./HW4 inventory_input customer_input inventory_output customer_output

Example:

    ./HW4 inventory_small.txt customer_small.txt inventory_output.txt customer_output.txt
