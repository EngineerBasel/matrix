# Matrix Library — API Reference (`matrix.h`)

This document provides a complete technical specification for every data type, function, parameter, return value, memory behavior, and edge case in the `matrix` C library.

---

## Table of Contents

- [Data Structures](#data-structures)
  - [`struct matrix`](#struct-matrix)
- [Initialization & Memory Management](#initialization--memory-management)
  - [`init_matrix`](#init_matrix)
  - [`create_matrix`](#create_matrix)
  - [`create_identity_matrix`](#create_identity_matrix)
  - [`free_matrix`](#free_matrix)
- [Element Access & Manipulation](#element-access--manipulation)
  - [`get_matrix_element`](#get_matrix_element)
  - [`set_matrix_element`](#set_matrix_element)
  - [`matrix_fill`](#matrix_fill)
  - [`matrix_copy`](#matrix_copy)
- [Arithmetic Operations](#arithmetic-operations)
  - [`matrix_add`](#matrix_add)
  - [`matrix_sub`](#matrix_sub)
  - [`matrix_mul`](#matrix_mul)
  - [`matrix_scalar_mul`](#matrix_scalar_mul)
- [Matrix Transformations & Comparisons](#matrix-transformations--comparisons)
  - [`matrix_transpose`](#matrix_transpose)
  - [`matrix_triu`](#matrix_triu)
  - [`matrix_equal`](#matrix_equal)
- [Random Matrix Generation](#random-matrix-generation)
  - [`matrix_rand`](#matrix_rand)
  - [`matrix_ranged_rand`](#matrix_ranged_rand)
- [Input / Output Utilities](#input--output-utilities)
  - [`print_matrix`](#print_matrix)

---

## Data Structures

### `struct matrix`

```c
typedef struct matrix {
  size_t rows;
  size_t cols;
  double *data;
} matrix;
```

Represents a dense 2D matrix of double-precision floating-point values stored in **row-major** contiguous memory.

| Field | Type | Description |
| :--- | :--- | :--- |
| `rows` | `size_t` | Number of rows in the matrix ($0$ when empty/unallocated). |
| `cols` | `size_t` | Number of columns in the matrix ($0$ when empty/unallocated). |
| `data` | `double *` | Pointer to a heap-allocated array of size `rows * cols`, or `NULL` if unallocated. Element $(r, c)$ is located at `data[r * cols + c]`. |

> **Memory Ownership Rule:** Any `matrix` instance must be initialized with `init_matrix()` before being passed to creation or output functions, and cleaned up with `free_matrix()` when no longer needed.

---

## Initialization & Memory Management

### `init_matrix`

```c
matrix init_matrix(void);
```

Creates and returns an empty, safe-to-use `matrix` struct on the stack without allocating heap memory.

- **Parameters:** None.
- **Returns:** A `matrix` value with `rows = 0`, `cols = 0`, and `data = NULL`.
- **Example:**
  ```c
  matrix A = init_matrix();
  ```

---

### `create_matrix`

```c
bool create_matrix(matrix *matrix_ptr, size_t rows, size_t cols);
```

Allocates a zero-initialized $rows \times cols$ matrix. If `matrix_ptr` already holds allocated memory, `free_matrix(matrix_ptr)` is called internally before allocating the new buffer.

- **Parameters:**
  - `matrix_ptr`: Pointer to an initialized `matrix` struct.
  - `rows`: Number of rows (must be $> 0$).
  - `cols`: Number of columns (must be $> 0$).
- **Returns:**
  - `true` on successful allocation.
  - `false` if `matrix_ptr == NULL`, `rows == 0`, `cols == 0`, `rows * cols` overflows `SIZE_MAX`, or `calloc` fails. On invalid dimensions, `*matrix_ptr` is reset via `init_matrix()`.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

### `create_identity_matrix`

```c
bool create_identity_matrix(matrix *matrix_ptr, size_t rows_or_cols);
```

Allocates a square $N \times N$ identity matrix $I_N$ where $I_{i,j} = 1.0$ when $i = j$ and $0.0$ otherwise.

- **Parameters:**
  - `matrix_ptr`: Pointer to an initialized `matrix` struct.
  - `rows_or_cols`: Dimension $N$ for both rows and columns (must be $> 0$).
- **Returns:** `true` on success, `false` if allocation fails or parameters are invalid.
- **Time Complexity:** $\mathcal{O}(N^2)$

---

### `free_matrix`

```c
bool free_matrix(matrix *matrix_ptr);
```

Releases the heap memory owned by `matrix_ptr->data` and resets the struct fields to `{0, 0, NULL}`.

- **Parameters:**
  - `matrix_ptr`: Pointer to the `matrix` struct to free.
- **Returns:**
  - `true` if `data` was non-`NULL` and freed successfully.
  - `false` if `matrix_ptr == NULL` or `matrix_ptr->data == NULL` (in the latter case, `rows` and `cols` are still normalized to `0`).

---

## Element Access & Manipulation

### `get_matrix_element`

```c
bool get_matrix_element(const matrix *matrix_ptr, size_t row, size_t col, double *element);
```

Retrieves the value at zero-based index `(row, col)`.

- **Parameters:**
  - `matrix_ptr`: Pointer to the source matrix.
  - `row`: Zero-based row index ($0 \le \text{row} < \text{rows}$).
  - `col`: Zero-based column index ($0 \le \text{col} < \text{cols}$).
  - `element`: Output pointer where the retrieved `double` value will be stored.
- **Returns:** `true` on success; `false` if `matrix_ptr == NULL`, `element == NULL`, or indices are out of bounds.
- **Time Complexity:** $\mathcal{O}(1)$

---

### `set_matrix_element`

```c
bool set_matrix_element(matrix *matrix_ptr, size_t row, size_t col, double element);
```

Assigns `element` to zero-based index `(row, col)`.

- **Parameters:**
  - `matrix_ptr`: Pointer to the target matrix.
  - `row`: Zero-based row index ($0 \le \text{row} < \text{rows}$).
  - `col`: Zero-based column index ($0 \le \text{col} < \text{cols}$).
  - `element`: The `double` value to write.
- **Returns:** `true` on success; `false` if `matrix_ptr == NULL` or indices are out of bounds.
- **Time Complexity:** $\mathcal{O}(1)$

---

### `matrix_fill`

```c
bool matrix_fill(matrix *matrix_ptr, double value);
```

Overwrites every entry in an already-allocated matrix with `value`.

- **Parameters:**
  - `matrix_ptr`: Pointer to the target matrix.
  - `value`: Constant `double` value assigned to all elements.
- **Returns:** `true` on success; `false` if `matrix_ptr == NULL`.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

### `matrix_copy`

```c
bool matrix_copy(matrix *dest_matrix, const matrix *source_matrix);
```

Performs a deep copy of `source_matrix` into `dest_matrix`. Safe when `dest_matrix == source_matrix`.

- **Parameters:**
  - `dest_matrix`: Pointer to the destination matrix (existing data will be freed).
  - `source_matrix`: Pointer to the source matrix to copy.
- **Returns:** `true` on success; `false` if either pointer is `NULL`, `source_matrix` has zero dimensions, or allocation fails.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

## Arithmetic Operations

### `matrix_add`

```c
bool matrix_add(matrix *result_matrix, const matrix *first_matrix, const matrix *second_matrix);
```

Computes element-wise matrix addition: $\text{result} = \text{first} + \text{second}$. Aliasing-safe (e.g., `matrix_add(&A, &A, &B)`).

- **Parameters:**
  - `result_matrix`: Pointer to the output matrix.
  - `first_matrix`: Pointer to the first operand matrix.
  - `second_matrix`: Pointer to the second operand matrix.
- **Returns:** `true` on success; `false` if any pointer is `NULL`, dimensions do not match (`first->rows != second->rows || first->cols != second->cols`), or allocation fails.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

### `matrix_sub`

```c
bool matrix_sub(matrix *result_matrix, const matrix *first_matrix, const matrix *second_matrix);
```

Computes element-wise matrix subtraction: $\text{result} = \text{first} - \text{second}$. Aliasing-safe.

- **Parameters:**
  - `result_matrix`: Pointer to the output matrix.
  - `first_matrix`: Pointer to the minuend matrix.
  - `second_matrix`: Pointer to the subtrahend matrix.
- **Returns:** `true` on success; `false` if any pointer is `NULL`, dimensions do not match, or allocation fails.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

### `matrix_mul`

```c
bool matrix_mul(matrix *result_matrix, const matrix *first_matrix, const matrix *second_matrix);
```

Computes standard matrix multiplication: $\text{result} = \text{first} \times \text{second}$, where $\text{first}$ is $M \times K$, $\text{second}$ is $K \times N$, and $\text{result}$ becomes $M \times N$. Uses cache-friendly `i-k-j` loop ordering and is aliasing-safe.

- **Parameters:**
  - `result_matrix`: Pointer to the output matrix.
  - `first_matrix`: Pointer to the left-hand matrix ($M \times K$).
  - `second_matrix`: Pointer to the right-hand matrix ($K \times N$).
- **Returns:** `true` on success; `false` if any pointer is `NULL`, inner dimensions do not match (`first_matrix->cols != second_matrix->rows`), or allocation fails.
- **Time Complexity:** $\mathcal{O}(M \cdot K \cdot N)$

---

### `matrix_scalar_mul`

```c
bool matrix_scalar_mul(matrix *result_matrix, double scaler);
```

Scales all elements of `result_matrix` in-place by `scaler`: $A_{i,j} \leftarrow \text{scaler} \cdot A_{i,j}$.

- **Parameters:**
  - `result_matrix`: Pointer to the matrix to scale in-place.
  - `scaler`: Scalar multiplier.
- **Returns:** `true` on success; `false` if `result_matrix == NULL`.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

## Matrix Transformations & Comparisons

### `matrix_transpose`

```c
bool matrix_transpose(matrix *dest_matrix, const matrix *source_matrix);
```

Computes the transpose $B = A^T$ such that $B_{j,i} = A_{i,j}$. If `source_matrix` has dimensions $M \times N$, `dest_matrix` will have dimensions $N \times M$. Aliasing-safe (`matrix_transpose(&A, &A)`).

- **Parameters:**
  - `dest_matrix`: Pointer to the destination matrix.
  - `source_matrix`: Pointer to the source matrix.
- **Returns:** `true` on success; `false` if either pointer is `NULL` or allocation fails.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

### `matrix_triu`

```c
bool matrix_triu(matrix *dest_matrix, const matrix *source_matrix);
```

Extracts the upper triangular portion of `source_matrix` into `dest_matrix`, setting all elements below the main diagonal ($i > j$) to `0.0`. Aliasing-safe.

- **Parameters:**
  - `dest_matrix`: Pointer to the destination matrix.
  - `source_matrix`: Pointer to the source matrix.
- **Returns:** `true` on success; `false` if either pointer is `NULL` or allocation fails.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

### `matrix_equal`

```c
bool matrix_equal(const matrix *first_matrix, const matrix *second_matrix, double epsilon);
```

Checks whether two matrices have identical dimensions and every corresponding pair of elements differs by at most `epsilon`:
$$|A_{i,j} - B_{i,j}| \le \epsilon$$

- **Parameters:**
  - `first_matrix`: Pointer to the first matrix.
  - `second_matrix`: Pointer to the second matrix.
  - `epsilon`: Non-negative floating-point error tolerance.
- **Returns:** `true` if dimensions match and all elements satisfy $|A_{i,j} - B_{i,j}| \le \epsilon$; `false` if dimensions differ or any element pair exceeds `epsilon`.
- **Time Complexity:** $\mathcal{O}(\text{rows} \times \text{cols})$

---

## Random Matrix Generation

### `matrix_rand`

```c
bool matrix_rand(matrix *matrix_ptr, size_t rows, size_t cols);
```

Allocates a $rows \times cols$ matrix populated with uniform pseudo-random `double` values in the interval $[-1.0, 1.0]$. Seeds the PRNG with `srand(time(0))`.

- **Parameters:**
  - `matrix_ptr`: Pointer to an initialized `matrix` struct.
  - `rows`: Number of rows ($> 0$).
  - `cols`: Number of columns ($> 0$).
- **Returns:** `true` on success; `false` if `matrix_ptr == NULL` or allocation fails.

---

### `matrix_ranged_rand`

```c
bool matrix_ranged_rand(matrix *matrix_ptr, size_t rows, size_t cols, double range_start, double range_end);
```

Allocates a $rows \times cols$ matrix populated with uniform pseudo-random `double` values in the interval $[\text{range\_start}, \text{range\_end}]$. Seeds the PRNG with `srand(time(0))`.

- **Parameters:**
  - `matrix_ptr`: Pointer to an initialized `matrix` struct.
  - `rows`: Number of rows ($> 0$).
  - `cols`: Number of columns ($> 0$).
  - `range_start`: Lower bound of the random interval.
  - `range_end`: Upper bound of the random interval.
- **Returns:** `true` on success; `false` if `matrix_ptr == NULL` or allocation fails.

---

## Input / Output Utilities

### `print_matrix`

```c
void print_matrix(const matrix *matrix_ptr);
```

Formats and prints the contents of `matrix_ptr` to `stdout` using `%9.4g` formatting per element, enclosed by `|` borders.

- **Parameters:**
  - `matrix_ptr`: Pointer to the matrix to display.
- **Returns:** `void`. Prints diagnostic messages if `matrix_ptr == NULL` or the matrix is empty.
- **Example Output:**
  ```text
  Matrix:
  |         4         2 |
  |         1         3 |
  ```