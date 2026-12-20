# Lambda Calculus Reducer

A Haskell command-line program that parses and reduces lambda calculus expressions, developed for a Programming Languages course at Rensselaer Polytechnic Institute.

**Authors:** Tristan Wilson and Christopher Roe

## Features

- Beta reduction using leftmost-outermost order
- Capture-avoiding substitution and alpha renaming
- Eta conversion
- Parsing nested applications and abstractions
- Line-by-line input, output, and parse-error reporting

## Build

Requires GHC and the `parsec` package.

```sh
ghc -package parsec main.hs -o lambdaReducer
```

## Run

```sh
./lambdaReducer input.lambda.txt output.lambda.txt
```

On Windows, use `.\lambdaReducer.exe` instead of `./lambdaReducer`.

Enter one expression per line. A lambda abstraction has the form `\x.E`; parenthesize applications within its body, as in `\x.(f x)`. For example:

| Input | Reduced expression |
| --- | --- |
| `(\x.x y)` | `y` |
| `\x.(f x)` | `f` |
| `(\x.\y.x y)` | `\z.y` |

## Tests

The original 10 expressions are in `input.lambda.txt`, with their expected results in `expected.lambda.txt`. Additional cases are in `tests/`.

```sh
./lambdaReducer input.lambda.txt output.lambda.txt
diff expected.lambda.txt output.lambda.txt
./lambdaReducer tests/edge-cases.lambda.txt tests/actual.txt
diff tests/edge-cases.expected.txt tests/actual.txt
```

Not all untyped lambda calculus expressions have a normal form; requests to normalize such expressions may not terminate.

The course provided the original parsing and file-handling helper.
