#include "../s21_matrix.h"

int s21_error_matrix(matrix_t *mat) {
  return (mat == NULL || mat->matrix == NULL || mat->rows <= 0 ||
          mat->columns <= 0);
}

int s21_error_eq_matrix(matrix_t *A, matrix_t *B) {
  int flag = 1;
  if (s21_error_matrix(A) == 0) {
    if (s21_error_matrix(B) == 0)
      flag = (A->rows == B->rows && A->columns == B->columns) ? 0 : 2;
  }
  return flag;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int flag = s21_error_eq_matrix(A, B) == 0;
  for (int i = 0; flag == 1 && i < A->rows; i++) {
    for (int j = 0; flag == 1 && j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-6) flag = FAILURE;
    }
  }
  return flag;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int flag = OK;

  if (!result) {
    flag = INCORRECT_ERROR;
  } else {
    int er_flag = s21_error_eq_matrix(A, B);
    if (er_flag != 0) {
      flag = (er_flag == 1) ? INCORRECT_ERROR : EXECUTION_ERROR;
    } else {
      flag = s21_create_matrix(A->rows, A->columns, result);
      if (flag == OK) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < A->columns; j++) {
            result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
          }
        }
      }
    }
  }

  return flag;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int flag = OK;

  if (!result) {
    flag = INCORRECT_ERROR;
  } else {
    int er_flag = s21_error_eq_matrix(A, B);
    if (er_flag != 0) {
      flag = (er_flag == 1) ? INCORRECT_ERROR : EXECUTION_ERROR;
    } else {
      flag = s21_create_matrix(A->rows, A->columns, result);
      if (flag == OK) {
        for (int i = 0; i < A->rows; i++) {
          for (int j = 0; j < A->columns; j++) {
            result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
          }
        }
      }
    }
  }

  return flag;
}

int s21_mult_number(matrix_t *A, double num, matrix_t *result) {
  int flag = OK;

  if (!result) {
    flag = INCORRECT_ERROR;
  } else if (s21_error_matrix(A)) {
    flag = INCORRECT_ERROR;
  } else {
    flag = s21_create_matrix(A->rows, A->columns, result);
    if (flag == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] * num;
        }
      }
    }
  }

  return flag;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int flag = OK;

  if (!A || !B || !result) {
    flag = INCORRECT_ERROR;
  } else if (s21_error_matrix(A) || s21_error_matrix(B)) {
    flag = INCORRECT_ERROR;
  } else if (A->columns != B->rows) {
    flag = EXECUTION_ERROR;
  } else {
    flag = s21_create_matrix(A->rows, B->columns, result);
    if (flag == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->columns; j++) {
          result->matrix[i][j] = 0.0;
          for (int k = 0; k < A->columns; k++) {
            result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
          }
        }
      }
    }
  }

  return flag;
}
