#include "matrix.h"
#include <math.h>
#include <pthread_time.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

matrix init_matrix() {
  matrix mat = {.rows = 0, .cols = 0, .data = NULL};
  return mat;
}

bool create_matrix(matrix *matrix_ptr, size_t rows, size_t cols) {
  if (matrix_ptr == NULL) {
    return false;
  }
  if (rows == 0 || cols == 0 || rows > SIZE_MAX / cols) {
    *matrix_ptr = init_matrix();
    return false;
  }
  free_matrix(matrix_ptr);
  matrix_ptr->data = (double *)calloc(rows * cols, sizeof(double));
  if (matrix_ptr->data == NULL) {
    matrix_ptr->rows = 0;
    matrix_ptr->cols = 0;
    return false;
  }
  matrix_ptr->rows = rows;
  matrix_ptr->cols = cols;
  return true;
}

bool get_matrix_element(const matrix *matrix_ptr, size_t row, size_t col,
                        double *element) {
  if (matrix_ptr == NULL || element == NULL) {
    return false;
  }
  if (row >= matrix_ptr->rows || col >= matrix_ptr->cols) {
    return false;
  }
  *element = matrix_ptr->data[row * matrix_ptr->cols + col];
  return true;
}

bool set_matrix_element(matrix *matrix_ptr, size_t row, size_t col,
                        double element) {
  if (matrix_ptr == NULL) {
    return false;
  }
  if (row >= matrix_ptr->rows || col >= matrix_ptr->cols) {
    return false;
  }
  matrix_ptr->data[row * matrix_ptr->cols + col] = element;
  return true;
}

bool create_identity_matrix(matrix *matrix_ptr, size_t rows_or_cols) {
  if (!create_matrix(matrix_ptr, rows_or_cols, rows_or_cols)) {
    return false;
  }
  for (size_t i = 0; i < matrix_ptr->rows; i++) {
    for (size_t j = 0; j < matrix_ptr->cols; j++) {
      double element;
      if (i == j) {
        element = 1.0;
      } else {
        element = 0.0;
      }
      set_matrix_element(matrix_ptr, i, j, element);
    }
  }
  return true;
}

bool matrix_add(matrix *result_matrix, const matrix *first_matrix,
                const matrix *second_matrix) {
  if (first_matrix == NULL || second_matrix == NULL || result_matrix == NULL) {
    return false;
  }
  if (first_matrix->rows != second_matrix->rows ||
      first_matrix->cols != second_matrix->cols) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, first_matrix->rows, first_matrix->cols)) {
    return false;
  }
  for (size_t i = 0; i < second_matrix->rows * second_matrix->cols; ++i) {
    temp.data[i] = first_matrix->data[i] + second_matrix->data[i];
  }
  free_matrix(result_matrix);
  *result_matrix = temp;
  return true;
}

bool matrix_sub(matrix *result_matrix, const matrix *first_matrix,
                const matrix *second_matrix) {
  if (first_matrix == NULL || second_matrix == NULL || result_matrix == NULL) {
    return false;
  }
  if (first_matrix->rows != second_matrix->rows ||
      first_matrix->cols != second_matrix->cols) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, first_matrix->rows, first_matrix->cols)) {
    return false;
  }
  for (size_t i = 0; i < second_matrix->rows * second_matrix->cols; ++i) {
    temp.data[i] = first_matrix->data[i] - second_matrix->data[i];
  }
  free_matrix(result_matrix);
  *result_matrix = temp;
  return true;
}

bool matrix_mul(matrix *result_matrix, const matrix *first_matrix,
                const matrix *second_matrix) {
  if (first_matrix == NULL || second_matrix == NULL || result_matrix == NULL) {
    return false;
  }
  if (first_matrix->cols != second_matrix->rows) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, first_matrix->rows, second_matrix->cols)) {
    return false;
  }
  for (size_t res_i = 0; res_i < temp.rows; res_i++) {
    for (size_t k = 0; k < first_matrix->cols; k++) {
      double first_element = first_matrix->data[res_i * first_matrix->cols + k];
      for (size_t res_j = 0; res_j < temp.cols; res_j++) {
        temp.data[res_i * temp.cols + res_j] +=
            first_element *
            second_matrix->data[k * second_matrix->cols + res_j];
      }
    }
  }
  free_matrix(result_matrix);
  *result_matrix = temp;
  return true;
}

bool matrix_scalar_mul(matrix *matrix_ptr, double scaler) {
  if (matrix_ptr == NULL) {
    return false;
  }
  for (size_t i = 0; i < matrix_ptr->rows * matrix_ptr->cols; ++i) {
    matrix_ptr->data[i] *= scaler;
  }
  return true;
}

bool matrix_copy(matrix *dest_matrix, const matrix *source_matrix) {
  if (dest_matrix == NULL || source_matrix == NULL) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, source_matrix->rows, source_matrix->cols)) {
    return false;
  }
  for (size_t i = 0; i < source_matrix->cols * source_matrix->rows; ++i) {
    temp.data[i] = source_matrix->data[i];
  }
  free_matrix(dest_matrix);
  *dest_matrix = temp;
  return true;
}

bool matrix_transpose(matrix *dest_matrix, const matrix *source_matrix) {
  if (dest_matrix == NULL || source_matrix == NULL) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, source_matrix->cols, source_matrix->rows)) {
    return false;
  }
  for (size_t i = 0; i < temp.cols; i++) {
    for (size_t j = 0; j < temp.rows; j++) {
      temp.data[j * temp.cols + i] =
          source_matrix->data[i * source_matrix->cols + j];
    }
  }
  free_matrix(dest_matrix);
  *dest_matrix = temp;
  return true;
}

bool matrix_equal(const matrix *first_matrix, const matrix *second_matrix,
                  double epsilon) {
  if (first_matrix == NULL || second_matrix == NULL) {
    return true;
  }
  if (first_matrix->rows != second_matrix->rows ||
      first_matrix->cols != second_matrix->cols) {
    return false;
  }
  for (size_t i = 0; i < first_matrix->rows * first_matrix->cols; ++i) {
    double error = first_matrix->data[i] - second_matrix->data[i];
    if (fabs(error) > epsilon) {
      return false;
    }
  }
  return true;
}

bool matrix_fill(matrix *matrix_ptr, double value) {
  if (matrix_ptr == NULL) {
    return false;
  }
  for (size_t i = 0; i < matrix_ptr->rows * matrix_ptr->cols; ++i) {
    matrix_ptr->data[i] = value;
  }
  return true;
}

bool matrix_triu(matrix *dest_matrix, const matrix *source_matrix) {
  if (dest_matrix == NULL || source_matrix == NULL) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, source_matrix->rows, source_matrix->cols)) {
    return false;
  }
  for (size_t i = 0; i < source_matrix->rows; ++i) {
    for (size_t j = i; j < source_matrix->cols; ++j) {
      temp.data[i * temp.cols + j] =
          source_matrix->data[i * source_matrix->cols + j];
    }
  }
  free_matrix(dest_matrix);
  *dest_matrix = temp;
  return true;
}

bool matrix_rand(matrix *matrix_ptr, size_t rows, size_t cols) {
  if (matrix_ptr == NULL) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, rows, cols)) {
    return false;
  }
  srand(time(0));
  for (size_t i = 0; i < temp.rows * temp.cols; ++i) {
    temp.data[i] = -1.0f + ((double)rand() / (double)RAND_MAX) * 2.0f;
  }
  free_matrix(matrix_ptr);
  *matrix_ptr = temp;
  return true;
}

bool matrix_ranged_rand(matrix *matrix_ptr, size_t rows, size_t cols,
                        double range_start, double range_end) {
  if (matrix_ptr == NULL) {
    return false;
  }
  matrix temp = init_matrix();
  if (!create_matrix(&temp, rows, cols)) {
    return false;
  }
  srand(time(0));
  for (size_t i = 0; i < temp.rows * temp.cols; ++i) {
    temp.data[i] = range_start + ((double)rand() / (double)RAND_MAX) *
                                     (range_end - range_start);
  }
  free_matrix(matrix_ptr);
  *matrix_ptr = temp;
  return true;
}

void print_matrix(const matrix *matrix_ptr) {
  if (matrix_ptr == NULL) {
    puts("Error: No Matrix To Print");
    return;
  }
  if (matrix_ptr->rows * matrix_ptr->cols == 0) {
    puts("Info: Marrix Is Empty");
    return;
  }
  puts("Matrix:");
  for (size_t i = 0; i < matrix_ptr->rows; i++) {
    putchar('|');
    putchar(' ');
    for (size_t j = 0; j < matrix_ptr->cols; j++) {
      double element = 0.0;
      get_matrix_element(matrix_ptr, i, j, &element);
      printf("%9.4g ", element);
    }
    putchar('|');
    putchar('\n');
  }
}

bool free_matrix(matrix *matrix_ptr) {
  if (matrix_ptr == NULL) {
    return false;
  }
  if (matrix_ptr->data == NULL) {
    matrix_ptr->rows = 0;
    matrix_ptr->cols = 0;
    return false;
  }
  free(matrix_ptr->data);
  *matrix_ptr = init_matrix();
  return true;
}
