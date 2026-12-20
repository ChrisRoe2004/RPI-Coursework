# Loop Invariants and Formal Verification

A collection of Dafny implementations from CSCI 2600 (Principles of Software) at Rensselaer Polytechnic Institute. The project explores proving the correctness and termination of iterative algorithms using formal specifications.

## Algorithms

| File | Algorithm |
| --- | --- |
| `problem1.dfy` | Sum of the first n natural numbers |
| `problem2.dfy` | Integer square root using successive odd-number subtraction; returns -1 for negative inputs |
| `problem3.dfy` | Differences between adjacent array elements |
| `problem4.dfy` | In-place red/blue partition (simplified Dutch National Flag problem) |
| `demo.dfy` | Example calls and output |

## Verification

Requires [Dafny](https://github.com/dafny-lang/dafny/releases) (tested with 4.11.0).

From the project directory:

```sh
dafny verify problem1.dfy problem2.dfy problem3.dfy problem4.dfy demo.dfy
```

## Running the demonstration

With Python 3 installed, run:

```sh
dafny run --target:py demo.dfy
```

Example output:

```text
Sum of 1 through 10: 55
Integer square root of 20: 4
Integer square root of -10: -1
Adjacent differences: [2, 3, 4, 5]
Partitioned colors: rrrbb (boundary: 3)
```

## Concepts

- Preconditions and postconditions
- Loop invariants and termination measures
- Quantified array specifications
- Multiset preservation during in-place partitioning
