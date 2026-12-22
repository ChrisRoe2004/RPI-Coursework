# Lambda Calculus Reducer

**Course:** CSCI 4430 – Programming Languages  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Fall 2024  
**Language:** Haskell

## Overview

A functional programming project that parses and reduces
untyped lambda calculus expressions using symbolic
substitution and evaluation rules.

Developed by Tristan Wilson and Christopher Roe.

## Features

- Parsing lambda abstractions and function applications
- Leftmost-outermost beta reduction
- Capture-avoiding substitution
- Alpha renaming
- Eta conversion
- Line-by-line expression evaluation
- Parse-error reporting
- File-based input and output

## Program Structure

- `main.hs` – Lambda calculus reduction and substitution logic.
- `PA1Helper.hs` – Course-provided parsing and file-handling helper.
- `input.lambda.txt` – Original sample expressions.
- `expected.lambda.txt` – Expected reduction results.
- `tests/` – Additional reduction and edge-case examples.

## Concepts Demonstrated

- Functional programming
- Lambda calculus
- Recursion
- Pattern matching
- Symbolic computation
- Capture-avoiding substitution
- Expression parsing
- Normal-order reduction

## Compilation

Requires GHC and the Parsec package.

    ghc -package parsec main.hs -o lambdaReducer

## Usage

    ./lambdaReducer input.lambda.txt output.lambda.txt

On Windows, use `.\lambdaReducer.exe` instead of
`./lambdaReducer`.

The program reads one lambda expression per line and
writes the corresponding reduced expressions to the
output file.

To run the additional test cases:

    ./lambdaReducer tests/edge-cases.lambda.txt tests/actual.txt

Compare the output files against their corresponding
expected results. Expressions without a normal form
may not terminate.
