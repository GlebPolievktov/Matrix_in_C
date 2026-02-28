#include "../s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *res) {
  int flag = s21_error_matrix(A);
  if (flag == 0) {
    flag = s21_create_matrix(A->columns, A->rows, res);
    if (flag == 0) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          res->matrix[j][i] = A->matrix[i][j];
        }
      }
    }
  }
  return flag;
}
int s21_get_minor(matrix_t *A, int r, int c, matrix_t *mn) {
  int flag = OK;
  if (!A || !mn) {
    flag = INCORRECT_ERROR;
  } else if (s21_error_matrix(A)) {
    flag = INCORRECT_ERROR;
  } else if (r < 0 || r >= A->rows || c < 0 || c >= A->columns) {
    flag = INCORRECT_ERROR;
  } else if (A->rows < 2 || A->columns < 2) {
    flag = EXECUTION_ERROR;
  } else {
    flag = s21_create_matrix(A->rows - 1, A->columns - 1, mn);
    if (flag == OK) {
      int minor_i = 0;

      for (int i = 0; i < A->rows; i++) {
        if (i != r) {
          int minor_j = 0;

          for (int j = 0; j < A->columns; j++) {
            if (j != c) {
              mn->matrix[minor_i][minor_j] = A->matrix[i][j];
              minor_j++;
            }
          }
          minor_i++;
        }
      }
    }
  }

  return flag;
}

int s21_determinant(matrix_t *A, double *result) {
  int flag = OK;
  if (!A || !result) {
    flag = INCORRECT_ERROR;
  } else if (s21_error_matrix(A)) {
    flag = INCORRECT_ERROR;
  } else if (A->rows != A->columns) {
    flag = EXECUTION_ERROR;
  } else {
    if (A->rows == 1) {
      *result = A->matrix[0][0];
    } else if (A->rows == 2) {
      *result =
          A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    } else {
      *result = 0.0;
      for (int i = 0; i < A->columns; i++) {
        matrix_t m;
        flag = s21_get_minor(A, 0, i, &m);
        if (flag == OK) {
          double mn_det = 0.0;
          flag = s21_determinant(&m, &mn_det);
          s21_remove_matrix(&m);
          if (flag == OK) {
            double s = (i % 2 == 0) ? 1.0 : -1.0;
            *result = *result + A->matrix[0][i] * s * mn_det;
          }
        }
      }
    }
  }
  return flag;
}

int s21_calc_complements(matrix_t *A, matrix_t *res) {
  int flag = OK;
  if (!A || !res) {
    flag = INCORRECT_ERROR;
  } else if (s21_error_matrix(A)) {
    flag = INCORRECT_ERROR;
  } else if (A->rows != A->columns) {
    flag = EXECUTION_ERROR;
  } else if (A->rows < 1) {
    flag = EXECUTION_ERROR;
  } else {
    flag = s21_create_matrix(A->rows, A->columns, res);
    if (flag == OK) {
      if (A->rows == 1) {
        res->matrix[0][0] = 1.0;
      } else {
        for (int i = 0; i < A->rows && flag == OK; i++) {
          for (int j = 0; j < A->columns && flag == OK; j++) {
            matrix_t m;
            flag = s21_get_minor(A, i, j, &m);
            if (flag == OK) {
              double mn_det = 0.0;
              flag = s21_determinant(&m, &mn_det);
              s21_remove_matrix(&m);
              if (flag == OK) {
                double s = ((i + j) % 2 == 0) ? 1.0 : -1.0;
                res->matrix[i][j] = s * mn_det;
              }
            }
          }
        }
      }
    }
  }
  return flag;
}
int s21_inverse_matrix(matrix_t *A, matrix_t *res) {
  int flag = OK;
  if (!A || !res) {
    flag = INCORRECT_ERROR;
  } else if (s21_error_matrix(A)) {
    flag = INCORRECT_ERROR;
  } else if (A->rows != A->columns) {
    flag = EXECUTION_ERROR;
  } else {
    double det = 0.0;
    flag = s21_determinant(A, &det);
    if (flag == OK) {
      if (fabs(det) < 1e-7) {
        flag = EXECUTION_ERROR;
      } else {
        matrix_t compl;
        flag = s21_calc_complements(A, &compl);
        if (flag == OK) {
          matrix_t tr;
          flag = s21_transpose(&compl, &tr);
          s21_remove_matrix(&compl);
          if (flag == OK) {
            double inv_det = 1.0 / det;
            flag = s21_mult_number(&tr, inv_det, res);
            s21_remove_matrix(&tr);
          }
        }
      }
    }
  }
  return flag;
}
