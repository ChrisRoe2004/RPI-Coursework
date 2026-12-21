# Natural Language Database Queries

A Prolog program developed for Programming Languages at Rensselaer Polytechnic Institute. It interprets a restricted English-like query language using a definite clause grammar (DCG), then evaluates selection, projection, and filtering against a small database of Prolog facts.

## Authors

Chris Roe and Tristan Wilson.

Special thanks to Kiron Das for helping troubleshoot the regular-expression predicate in the original project.

## Requirements

- SWI-Prolog (tested with version 9.2.9)

The program uses the standard SWI-Prolog PCRE, readutil, lists, and apply libraries.

## Running the program

Open a terminal in the project folder. There are two modes.

Print the parsed query structures:

```bash
swipl -q -s main.pl -g main -t halt -- example.txt part1
```

Evaluate the queries and print the resulting tables:

```bash
swipl -q -s main.pl -g main -t halt -- example.txt part2
```

To run your own queries, edit `example.txt` or create another text file with one query per line and use that filename in the command.

## Examples

```text
Get all from employee.
Get ProductName and Price from product where Price is greater than 25.
Get CustomerID from customer where Country equals UK.
Get OrderID from order where either OrderDate is greater than 11-22-1996 or ShipperID equals 2.
```

The database contains customers, employees, orders, and products. Table and column names are case-sensitive. Dates follow the month-day-year format.

## Supported scope

- Parse restricted natural-language queries into structured Prolog lists.
- Select all columns or individually named columns from one or more tables.
- Filter with equality, less-than, and greater-than comparisons.
- Combine conditions with AND and OR.
- Compare numeric, date, and text values.
- Display resulting tables in the order of the database facts.

The grammar recognizes join and value-matching commands, but their evaluation returns empty tables, consistent with the supplied reference output. This is not a general SQL engine.

## Tests

```bash
swipl -q -s tests/smoke_tests.pl -g run_smoke_tests -t halt
```

The smoke tests compare both CLI modes and the internal filtered-table representation with the original expected outputs. Additional checks cover empty filtering results, nested logical conditions, decimals, text equality, date validation, and rejection of trailing tokens.

## Files

- `main.pl`: query grammar and evaluation
- `helper.pl`: tokenization, date parsing, and table formatting
- `facts.pl`: provided example database
- `example.txt`: original sample queries
- `tests/`: reference outputs and smoke tests
