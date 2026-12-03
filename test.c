#include "matrix.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  matrix mat_1 = init_matrix();
  matrix mat_2 = init_matrix();
  matrix mat_3 = init_matrix();
  if (!matrix_rand(&mat_1, 512, 512)) {
    fprintf(stderr, "Error: generate random matrix 1 is failed\n");
    return EXIT_FAILURE;
  }
  if (!matrix_rand(&mat_2, 512, 512)) {
    fprintf(stderr, "Error: generate random matrix 2 is failed\n");
    return EXIT_FAILURE;
  }
  uint64_t start_mul = clock();
  if (!matrix_mul(&mat_3, &mat_2, &mat_1)) {
    fprintf(stderr, "Error: matrix multiblication failed\n");
    return EXIT_FAILURE;
  }
  uint64_t end_mul = clock();
  double elapsed = (double) (end_mul - start_mul) / CLOCKS_PER_SEC;
  printf("Time Required For Multiplication: %lf\n", elapsed);
  free_matrix(&mat_1);
  free_matrix(&mat_2);
  free_matrix(&mat_3);
  return EXIT_SUCCESS;
}
