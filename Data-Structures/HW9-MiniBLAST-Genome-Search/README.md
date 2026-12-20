# MiniBLAST Genome Search

**Course:** CSCI 1200 – Data Structures  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2023  
**Language:** C++

## Overview

A simplified genome sequence search engine that
uses hash-based k-mer indexing to efficiently
identify DNA sequences within larger genomes
with configurable mismatch tolerances.

## Features

- DNA sequence indexing
- Configurable k-mer lengths
- Exact and approximate sequence matching
- Custom polynomial string hashing
- Linear probing for collision resolution
- Automatic hash table resizing
- Configurable initial table size
- Configurable occupancy thresholds
- Sequence position and mismatch reporting

## Program Structure

- `HW9.cpp` – Genome processing, command handling,
  sequence matching, and result generation.
- `hash.h` – Hash table implementation adapted
  from course laboratory material.

## Supporting Files

- `genome_small.txt`
- `genome_medium.txt`
- `genome_large.txt`
- `genome_larger.txt`
- `input_small.txt`
- `input_medium.txt`
- `input_large.txt`
- `input_larger.txt`

The genome and input files provide DNA sequences
and corresponding search commands for testing
across different dataset sizes.

## Concepts Demonstrated

- Hash tables
- Polynomial hash functions
- Linear probing
- Collision resolution
- Dynamic rehashing
- Load factor management
- K-mer indexing
- Approximate string matching
- Computational biology
- Algorithmic efficiency
- File input and output

## Compilation

    g++ -std=c++11 -O2 HW9.cpp -o HW9

## Usage

    ./HW9 < input_small.txt

Available commands:

- `genome filename` – Load a genome sequence.
- `table_size size` – Set the initial hash table size.
- `occupancy threshold` – Set the occupancy threshold.
- `kmer length` – Build the k-mer index.
- `query mismatches sequence` – Search for a sequence.
- `quit` – Terminate the program.

To save results to a file:

    ./HW9 < input_large.txt > output.txt
