# Loop Invariants and Formal Verification

**Course:** CSCI 2600 – Principles of Software  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2024  
**Language:** Dafny

## Overview

A collection of formally verified iterative algorithms that use
mathematical specifications and loop invariants to establish
functional correctness and termination.

## Features

- Summation of the first n natural numbers
- Integer square root calculation
- Adjacent array difference calculation
- In-place red and blue array partitioning
- Formal verification of algorithm correctness
- Executable demonstration of algorithm results

## Program Structure

- `problem1.dfy` – Natural number summation.
- `problem2.dfy` – Integer square root.
- `problem3.dfy` – Adjacent array differences.
- `problem4.dfy` – In-place color partitioning.
- `demo.dfy` – Demonstration of the algorithms.

## Concepts Demonstrated

- Formal verification
- Preconditions and postconditions
- Loop invariants
- Termination measures
- Quantified array specifications
- Multiset preservation
- In-place array manipulation

## Compilation

Requires Dafny and Python 3 for the demonstration.

    dafny verify problem1.dfy problem2.dfy problem3.dfy problem4.dfy demo.dfy

## Usage

    dafny run --target:py demo.dfy

The demonstration prints summation, integer square root,
array difference, and partitioning results.
