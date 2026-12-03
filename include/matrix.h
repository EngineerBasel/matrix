#ifndef MATRIX_H
#define MATRIX_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct matrix {
  size_t rows;
  size_t cols;
  double *data;
} matrix;

matrix init_matrix(void);
bool create_matrix(matrix *matrix_ptr, size_t rows, size_t cols);
bool get_matrix_element(const matrix *matrix_ptr, size_t row, size_t col,
                        double *element);
bool set_matrix_element(matrix *matrix_ptr, size_t row, size_t col,
                        double element);
bool create_identity_matrix(matrix *matrix_ptr, size_t rows_or_cols);
bool matrix_add(matrix *result_matrix, const matrix *first_matrix,
                const matrix *second_matrix);
bool matrix_sub(matrix *result_matrix, const matrix *first_matrix,
                const matrix *second_matrix);
bool matrix_mul(matrix *result_matrix, const matrix *first_matrix,
                const matrix *second_matrix);
bool matrix_scalar_mul(matrix *result_matrix, double scaler);
bool matrix_copy(matrix *dest_matrix, const matrix *source_matrix);
bool matrix_transpose(matrix *dest_matrix, const matrix *source_matrix);
bool matrix_equal(const matrix *first_matrix, const matrix *second_matrix,
                  double epsilon);
bool matrix_fill(matrix *matrix_ptr, double value);
bool matrix_triu(matrix *dest_matrix, const matrix *source_matrix);
bool matrix_rand(matrix *matrix_ptr, size_t rows, size_t cols);
bool matrix_ranged_rand(matrix *matrix_ptr, size_t rows, size_t cols,
                        double range_start, double range_end);
void print_matrix(const matrix *matrix_ptr);
bool free_matrix(matrix *matrix_ptr);

#endif
