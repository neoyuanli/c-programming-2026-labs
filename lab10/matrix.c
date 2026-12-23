#include "matrix.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *matrix_status_str(MatrixStatus status) {
  switch (status) {
    case MATRIX_OK:
      return "success";
    case MATRIX_ERR_NULL_PTR:
      return "null pointer";
    case MATRIX_ERR_INVALID_ARG:
      return "invalid argument";
    case MATRIX_ERR_NO_MEMORY:
      return "out of memory";
    case MATRIX_ERR_INDEX:
      return "index out of range";
    case MATRIX_ERR_SHAPE:
      return "shape mismatch";
    case MATRIX_ERR_SINGULAR:
      return "singular matrix";
  }
  return "unknown status";
}

static MatrixStatus check_matrix(const Matrix *A) {
  return (!A || !A->data) ? MATRIX_ERR_NULL_PTR : MATRIX_OK;
}

static MatrixStatus check_same_shape(const Matrix *A, const Matrix *B) {
  if (check_matrix(A) != MATRIX_OK || check_matrix(B) != MATRIX_OK) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (A->rows != B->rows || A->cols != B->cols) {
    return MATRIX_ERR_SHAPE;
  }
  return MATRIX_OK;
}

MatrixStatus matrix_create(Matrix *A, size_t rows, size_t cols) {
  if (!A) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (A->data || !rows || !cols) {
    return MATRIX_ERR_INVALID_ARG;
  }
  if (rows > SIZE_MAX / cols || rows * cols > SIZE_MAX / sizeof(double)) {
    return MATRIX_ERR_INVALID_ARG;
  }
  double *data = calloc(rows * cols, sizeof(*data));
  if (!data) {
    return MATRIX_ERR_NO_MEMORY;
  }
  A->rows = rows;
  A->cols = cols;
  A->data = data;
  return MATRIX_OK;
}

void matrix_free(Matrix *A) {
  if (!A) {
    return;
  }
  free(A->data);
  *A = (Matrix){0};
}

MatrixStatus matrix_set(Matrix *A, size_t i, size_t j, double value) {
  if (check_matrix(A) != MATRIX_OK) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (i >= A->rows || j >= A->cols) {
    return MATRIX_ERR_INDEX;
  }
  A->data[i * A->cols + j] = value;
  return MATRIX_OK;
}

MatrixStatus matrix_get(const Matrix *A, size_t i, size_t j, double *value) {
  if (check_matrix(A) != MATRIX_OK || !value) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (i >= A->rows || j >= A->cols) {
    return MATRIX_ERR_INDEX;
  }
  *value = A->data[i * A->cols + j];
  return MATRIX_OK;
}

MatrixStatus matrix_print(const Matrix *A) {
  if (check_matrix(A) != MATRIX_OK) {
    return MATRIX_ERR_NULL_PTR;
  }
  for (size_t i = 0; i < A->rows; ++i) {
    for (size_t j = 0; j < A->cols; ++j) {
      if (j) {
        putchar(' ');
      }
      printf("%g", A->data[i * A->cols + j]);
    }
    putchar('\n');
  }
  return MATRIX_OK;
}

MatrixStatus matrix_deep_copy(const Matrix *A, Matrix *B) {
  MatrixStatus status = check_same_shape(A, B);
  if (status != MATRIX_OK) {
    return status;
  }
  if (A == B) {
    return MATRIX_ERR_INVALID_ARG;
  }
  memcpy(B->data, A->data, A->rows * A->cols * sizeof(double));
  return MATRIX_OK;
}

MatrixStatus matrix_identity(Matrix *A) {
  if (check_matrix(A) != MATRIX_OK) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (A->rows != A->cols) {
    return MATRIX_ERR_SHAPE;
  }
  for (size_t i = 0; i < A->rows; ++i) {
    for (size_t j = 0; j < A->cols; ++j) {
      A->data[i * A->cols + j] = (i == j) ? 1.0 : 0.0;
    }
  }
  return MATRIX_OK;
}

static MatrixStatus check_three(const Matrix *A, const Matrix *B, Matrix *C) {
  if (!A || !B || !C || !A->data || !B->data || !C->data) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (C == A || C == B) {
    return MATRIX_ERR_INVALID_ARG;
  }
  if (A->rows != B->rows || A->cols != B->cols ||
      A->rows != C->rows || A->cols != C->cols) {
    return MATRIX_ERR_SHAPE;
  }
  return MATRIX_OK;
}

MatrixStatus matrix_add(const Matrix *A, const Matrix *B, Matrix *C) {
  MatrixStatus status = check_three(A, B, C);
  if (status != MATRIX_OK) {
    return status;
  }
  size_t n = A->rows * A->cols;
  for (size_t i = 0; i < n; ++i) {
    C->data[i] = A->data[i] + B->data[i];
  }
  return MATRIX_OK;
}

MatrixStatus matrix_sub(const Matrix *A, const Matrix *B, Matrix *C) {
  MatrixStatus status = check_three(A, B, C);
  if (status != MATRIX_OK) {
    return status;
  }
  size_t n = A->rows * A->cols;
  for (size_t i = 0; i < n; ++i) {
    C->data[i] = A->data[i] - B->data[i];
  }
  return MATRIX_OK;
}

MatrixStatus matrix_scalar_mul(const Matrix *A, double k, Matrix *B) {
  MatrixStatus status = check_same_shape(A, B);
  if (status != MATRIX_OK) {
    return status;
  }
  if (A == B) {
    return MATRIX_ERR_INVALID_ARG;
  }
  size_t n = A->rows * A->cols;
  for (size_t i = 0; i < n; ++i) {
    B->data[i] = k * A->data[i];
  }
  return MATRIX_OK;
}

MatrixStatus matrix_transpose(const Matrix *A, Matrix *B) {
  if (!A || !B || !A->data || !B->data) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (A == B) {
    return MATRIX_ERR_INVALID_ARG;
  }
  if (B->rows != A->cols || B->cols != A->rows) {
    return MATRIX_ERR_SHAPE;
  }
  for (size_t i = 0; i < A->rows; ++i) {
    for (size_t j = 0; j < A->cols; ++j) {
      B->data[j * B->cols + i] = A->data[i * A->cols + j];
    }
  }
  return MATRIX_OK;
}

MatrixStatus matrix_mul(const Matrix *A, const Matrix *B, Matrix *C) {
  if (!A || !B || !C || !A->data || !B->data || !C->data) {
    return MATRIX_ERR_NULL_PTR;
  }
  if (C == A || C == B) {
    return MATRIX_ERR_INVALID_ARG;
  }
  if (A->cols != B->rows || C->rows != A->rows || C->cols != B->cols) {
    return MATRIX_ERR_SHAPE;
  }
  for (size_t i = 0; i < C->rows; ++i) {
    for (size_t j = 0; j < C->cols; ++j) {
      double sum = 0.0;
      for (size_t k = 0; k < A->cols; ++k) {
        sum += A->data[i * A->cols + k] * B->data[k * B->cols + j];
      }
      C->data[i * C->cols + j] = sum;
    }
  }
  return MATRIX_OK;
}

/* Student exercise: implement Gaussian elimination with partial pivoting. */
MatrixStatus matrix_det(const Matrix *A, double *det) {
  (void)A;
  (void)det;
  return MATRIX_ERR_INVALID_ARG;
}

/* Student exercise: implement Gauss-Jordan elimination with partial pivoting. */
MatrixStatus matrix_inv(const Matrix *A, Matrix *A_inv) {
  (void)A;
  (void)A_inv;
  return MATRIX_ERR_INVALID_ARG;
}


