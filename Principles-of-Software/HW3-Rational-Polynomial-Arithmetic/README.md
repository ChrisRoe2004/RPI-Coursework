# Rational Polynomial Arithmetic

**Course:** CSCI 2600 – Principles of Software  
**Institution:** Rensselaer Polytechnic Institute  
**Semester:** Spring 2024  
**Language:** Java

## Overview

A Java library that represents and manipulates polynomials
with rational coefficients using an immutable abstract
data type. The library supports arithmetic, evaluation,
and calculus operations.

## Features

- Rational polynomial addition, subtraction, and multiplication
- Polynomial long division
- Polynomial evaluation using Horner's method
- Differentiation and antiderivative calculation
- Definite integration
- String parsing and polynomial formatting
- Arithmetic and regression testing

## Program Structure

- `src/main/java/hw3/RatPoly.java` – Rational polynomial operations.
- `src/main/java/hw3/RatNum.java` – Course-provided rational number class.
- `src/test/java/hw3/` – Original JUnit suites and additional regression tests.
- `pom.xml` – Maven build and dependency configuration.

The course provided the initial class specifications,
rational number implementation, portions of the polynomial
starter class, and original test suites.

## Concepts Demonstrated

- Abstract data types
- Immutability
- Representation invariants
- Rational arithmetic
- Polynomial algorithms
- Numerical evaluation
- Unit and regression testing

## Compilation

Requires Java 21 and Apache Maven.

    mvn compile

## Usage

    mvn clean test

The project is a reusable library rather than a standalone
application. Its JUnit tests exercise polynomial operations
and edge cases.

Example use from Java:

    RatPoly a = RatPoly.valueOf("x^2+2*x+1");
    RatPoly b = RatPoly.valueOf("x+1");

    System.out.println(a.div(b));
    System.out.println(a.differentiate());
    System.out.println(a.eval(2));
