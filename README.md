# Matrix — Lightweight C Linear Algebra Library

A clean, dependency-free, procedural C library for dense matrix operations (`double` precision) with safe memory management, overflow protection, and aliasing-safe arithmetic.

## Features

- **Zero External Dependencies**: Built strictly using the C standard library (`<stdbool.h>`, `<stddef.h>`, `<stdint.h>`, `<stdlib.h>`, `<stdio.h>`, `<math.h>`, `<time.h>`).
- **Safe Memory Management**:
  - Automatic `SIZE_MAX` overflow checks prior to allocation.
  - Zero-initialized allocations via `calloc`.
  - Safe reallocation and cleanup via `free_matrix`.
- **Aliasing-Safe Operations**: Arithmetic and transformation functions (`matrix_add`, `matrix_sub`, `matrix_mul`, `matrix_copy`, `matrix_transpose`, `matrix_triu`) compute results in temporary buffers before replacing the destination, making in-place calls like `matrix_mul(&A, &A, &B)` completely safe.
- **Comprehensive Matrix Operations**: Creation, identity initialization, element access, addition, subtraction, multiplication, scalar scaling, transposition, upper-triangular extraction, epsilon-based floating-point equality, and random matrix generation.

---

## Project Structure

```text
matrix/
├── include/
│   └── matrix.h          # Public API declarations and matrix struct definition
├── src/
│   └── matrix.c          # Core library implementation
├── tests/
│   └── matrix_test.c     # Unit tests
├── test.c                # Example / sandbox runner
└── MakeFile              # Build configuration