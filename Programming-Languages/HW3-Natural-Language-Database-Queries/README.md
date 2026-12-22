# Natural Language Database Queries

**Course:** CSCI 4430 – Programming Languages  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Fall 2024  
**Language:** Prolog

## Overview

A logic programming project that parses restricted
English-like database queries and evaluates table
selection, projection, and filtering against a database
of Prolog facts.

Developed by Chris Roe and Tristan Wilson. Special
thanks to Kiron Das for assistance troubleshooting
the regular-expression predicate.

## Features

- Natural-language query parsing
- Structured query representation
- Selection of all or specified table columns
- Filtering by equality and numerical comparisons
- Compound AND and OR conditions
- Numeric, date, and text comparisons
- Formatted result tables
- Separate parsing and evaluation modes

## Program Structure

- `main.pl` – Query grammar and evaluation logic.
- `helper.pl` – Tokenization, date parsing, and table formatting.
- `facts.pl` – Course-provided example database.
- `example.txt` – Original sample queries.
- `tests/` – Reference outputs and smoke tests.

## Concepts Demonstrated

- Logic programming
- Definite clause grammars
- Pattern matching
- Unification
- Recursive parsing
- Relational data representation
- Selection and projection
- Boolean condition evaluation

## Compilation

Requires SWI-Prolog. No separate compilation step
is needed because SWI-Prolog loads the source
files directly.

## Usage

To parse queries into structured Prolog lists:

    swipl -q -s main.pl -g main -t halt -- example.txt part1

To evaluate queries and print the resulting tables:

    swipl -q -s main.pl -g main -t halt -- example.txt part2

Example queries:

    Get all from employee.
    Get ProductName and Price from product where Price is greater than 25.
    Get CustomerID from customer where Country equals UK.
    Get OrderID from order where either OrderDate is greater than 11-22-1996 or ShipperID equals 2.

The example database contains customers, employees,
orders, and products. Table and column names are
case-sensitive.

The grammar recognizes join and value-matching
commands, but their evaluation returns empty tables,
consistent with the supplied reference output.

To run the smoke tests:

    swipl -q -s tests/smoke_tests.pl -g run_smoke_tests -t halt
