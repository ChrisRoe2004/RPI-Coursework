# Natural Language Processing

**Course:** CSCI 1100 – Computer Science I  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Fall 2022  
**Language:** Python

## Overview

A natural language processing program that analyzes
and compares two text documents using statistical
and set-based similarity measurements.

## Program

### hw6_sol.py

- Normalizes text and removes punctuation and stop words.
- Calculates average word length.
- Measures vocabulary diversity.
- Groups distinct words by length.
- Identifies word pairs within a specified separation.
- Calculates vocabulary and word-pair similarity
  using Jaccard similarity.

## Supporting Files

- `stop.txt` – List of common words excluded from analysis.
- `ex1.txt` – Sample text document.
- `ex2.txt` – Sample text document.
- `hamlet.txt` – Literary text for larger-scale analysis.

## Concepts Demonstrated

- Natural language processing
- Regular expressions
- Text normalization
- Set operations
- Jaccard similarity
- Statistical analysis
- File processing
- List comprehensions

## Usage

Run `python hw6_sol.py` and enter two text filenames
and the maximum separation between word pairs.
