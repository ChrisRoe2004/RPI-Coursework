# Rational Polynomial Arithmetic

A Java implementation of rational polynomial arithmetic developed for CSCI 2600 (Principles of Software) at Rensselaer Polytechnic Institute.

## Features

- Immutable rational polynomial abstract data type
- Addition, subtraction, multiplication, and polynomial long division
- Polynomial evaluation using Horner's method
- Differentiation, antiderivatives, and definite integration
- Rational coefficients, string parsing, and representation invariant checks
- JUnit tests for arithmetic, division, and edge cases

## Structure

- `src/main/java/hw3/RatPoly.java`: rational polynomial implementation
- `src/main/java/hw3/RatNum.java`: course-provided rational number class
- `src/test/java/hw3/`: course-provided JUnit suites and additional regression tests

## Running the tests

Requirements: Java 21 and Apache Maven.

From the project directory:

```bash
mvn clean test
```

This project is a reusable Java library rather than a standalone application.

## Example

```java
RatPoly a = RatPoly.valueOf("x^2+2*x+1");
RatPoly b = RatPoly.valueOf("x+1");

System.out.println(a.div(b));          // x+1
System.out.println(a.differentiate()); // 2*x+2
System.out.println(a.eval(2));         // 9.0
```

## Acknowledgments

The course provided the initial class specifications, the rational number implementation, portions of the polynomial starter class, and the original test suites.
