# Matrix Operations Calculator (C)

A dynamic memory-based matrix calculator in C supporting matrix addition and multiplication with dimension validation.

## Features
- Dynamic 2D array allocation and cleanup using `malloc` and `free`
- Matrix addition for matching dimensions
- Matrix multiplication with dimension compatibility verification (`cols(A) == rows(B)`)

## Compilation & Execution
```bash
gcc matrix_calculator.c -Wall -Wextra -o matrix_calculator
./matrix_calculator
```
