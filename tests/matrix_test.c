#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  matrix a = init_matrix();
  matrix b = init_matrix();
  matrix result = init_matrix();
  double a_data[4] = {21122.155155121, 0.122135, 0.2121312123133, 0.13251314};
  double b_data[6] = {0.7, 0.4, 0.6, 0.3, 5, 7};
  a.rows = 2;
  a.cols = 2;
  b.rows = 2;
  b.cols = 3;
  a.data = a_data;
  b.data = b_data;
  if (!matrix_mul(&result, &a, &b)) {
    puts("Error: Failed to mul matrix");
  }
  matrix copy = init_matrix();
  if (!matrix_copy(&copy, &a)) {
    puts("Error: Failed to copy matrix");
  }
  matrix transpose = init_matrix();
  if (!matrix_transpose(&transpose, &b)) {
    puts("Error: Failed to transpose matrix");
  }
  if (matrix_equal(&b, &b, 0.00000001)) {
    puts("SUCCESS: Matricies are equal");
  }
  print_matrix(&result);
  print_matrix(&copy);
  print_matrix(&transpose);
  free_matrix(&result);
  free_matrix(&copy);
  free_matrix(&transpose);
  return 0;
}
