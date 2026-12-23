#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

/* A pivot whose absolute value is below this tolerance is treated as zero. */
#define MATRIX_EPSILON 1e-10

typedef enum {
  MATRIX_OK = 0,
  MATRIX_ERR_NULL_PTR,
  MATRIX_ERR_INVALID_ARG,
  MATRIX_ERR_NO_MEMORY,
  MATRIX_ERR_INDEX,
  MATRIX_ERR_SHAPE,
  MATRIX_ERR_SINGULAR
} MatrixStatus;

/* Dense row-major matrix of real numbers. data[i * cols + j] is A[i][j].
   Initialize an empty matrix with Matrix A = {0}.

   Unless a function says otherwise, output matrices must be distinct from
   every input matrix. In-place operations such as matrix_add(&A, &B, &A),
   matrix_transpose(&A, &A), and matrix_mul(&A, &A, &A) are not supported and
   return MATRIX_ERR_INVALID_ARG. */
typedef struct {
  size_t rows;
  size_t cols;
  double *data;
} Matrix;

/* Return a readable description of a status code. */
const char *matrix_status_str(MatrixStatus status);

/* Allocate a zero-filled rows-by-cols matrix. A must be an empty object and
   both dimensions must be positive. */
MatrixStatus matrix_create(Matrix *A, size_t rows, size_t cols);

/* Free the matrix storage and reset A to the empty state. NULL is allowed. */
void matrix_free(Matrix *A);

/* Set or retrieve the element at zero-based row i, column j. */
MatrixStatus matrix_set(Matrix *A, size_t i, size_t j, double value);
MatrixStatus matrix_get(const Matrix *A, size_t i, size_t j, double *value);

/* Print one row per line, with elements separated by spaces. */
MatrixStatus matrix_print(const Matrix *A);

/* Copy A into an already allocated, same-sized matrix B. B must not be A. */
MatrixStatus matrix_deep_copy(const Matrix *A, Matrix *B);

/* Replace a square matrix A with the identity matrix. */
MatrixStatus matrix_identity(Matrix *A);

/* Compute C = A + B and C = A - B. All three matrices must have the same
   dimensions, and C must be distinct from both inputs (no in-place update). */
MatrixStatus matrix_add(const Matrix *A, const Matrix *B, Matrix *C);
MatrixStatus matrix_sub(const Matrix *A, const Matrix *B, Matrix *C);

/* Compute B = k * A. A and B must have the same dimensions and be distinct;
   in-place scaling is not supported. */
MatrixStatus matrix_scalar_mul(const Matrix *A, double k, Matrix *B);

/* Store the transpose of A in B; B must have rows=A->cols and cols=A->rows,
   and must be distinct from A. In-place transpose is not supported. */
MatrixStatus matrix_transpose(const Matrix *A, Matrix *B);

/* Compute C = A * B. The inner dimensions must match, C must have the
   resulting dimensions, and C must be distinct from both inputs. For example,
   matrix_mul(&A, &A, &C) is allowed, but matrix_mul(&A, &A, &A) is not. */
MatrixStatus matrix_mul(const Matrix *A, const Matrix *B, Matrix *C);

/* Compute the determinant of a square matrix using Gaussian elimination with
   partial pivoting. A pivot with |pivot| < MATRIX_EPSILON is treated as zero;
   in that case the determinant is reported as 0. */
MatrixStatus matrix_det(const Matrix *A, double *det);

/* Compute A_inv = A^-1 for a nonsingular square matrix using Gauss-Jordan
   elimination with partial pivoting. A_inv must be a distinct, preallocated
   square matrix of the same size. Returns MATRIX_ERR_SINGULAR when a pivot
   is smaller than MATRIX_EPSILON. */
MatrixStatus matrix_inv(const Matrix *A, Matrix *A_inv);

#endif
