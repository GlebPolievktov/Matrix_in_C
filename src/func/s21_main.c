#include "../s21_matrix.h"

int s21_create_matrix(int rows, int cols, matrix_t *result) {
  if (!result || rows <= 0 || cols <= 0) {
    return INCORRECT_ERROR;
  }

  result->matrix = NULL;
  result->rows = 0;
  result->columns = 0;

  result->matrix = (double **)malloc(rows * sizeof(double *));
  if (!result->matrix) {
    return MEMORY_ERROR;
  }

  double *data = (double *)malloc(rows * cols * sizeof(double));
  if (!data) {
    free(result->matrix);
    result->matrix = NULL;
    return MEMORY_ERROR;
  }

  for (int i = 0; i < rows * cols; i++) {
    data[i] = 0.0;
  }

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = data + i * cols;
  }

  result->rows = rows;
  result->columns = cols;

  return OK;
}

void s21_remove_matrix(matrix_t *mat) {
  if (mat != NULL && mat->matrix != NULL) {
    if (mat->rows > 0 && mat->matrix[0] != NULL) {
      free(mat->matrix[0]);
    }

    free(mat->matrix);
    mat->matrix = NULL;
    mat->columns = 0;
    mat->rows = 0;
  }
}
