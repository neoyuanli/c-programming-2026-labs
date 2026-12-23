#include "matrix.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifdef NDEBUG
#error "Do not compile the tests with NDEBUG defined."
#endif

static void Near(double actual, double expected) {
  assert(fabs(actual - expected) < 1e-9);
}

static void AssertEntries(const Matrix *A, const double expected[], size_t n) {
  assert(A != NULL && A->data != NULL);
  assert(A->rows * A->cols == n);
  for (size_t i = 0; i < n; ++i) {
    Near(A->data[i], expected[i]);
  }
}

static void TestStatusStr(void) {
  assert(strcmp(matrix_status_str(MATRIX_OK), "unknown status") != 0);
  assert(strcmp(matrix_status_str(MATRIX_ERR_SINGULAR), "unknown status") != 0);
  assert(strcmp(matrix_status_str(MATRIX_OK),
                matrix_status_str(MATRIX_ERR_NO_MEMORY)) != 0);
  assert(strcmp(matrix_status_str((MatrixStatus)99), "unknown status") == 0);
  puts("Passed TestStatusStr");
}

static void TestCreate(void) {
  Matrix A = {0};
  assert(matrix_create(NULL, 2, 2) == MATRIX_ERR_NULL_PTR);
  assert(matrix_create(&A, 0, 2) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_create(&A, 2, 0) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_create(&A, 2, 3) == MATRIX_OK);
  assert(A.rows == 2 && A.cols == 3 && A.data != NULL);
  const double zeros[] = {0, 0, 0, 0, 0, 0};
  AssertEntries(&A, zeros, 6);
  assert(matrix_create(&A, 1, 1) == MATRIX_ERR_INVALID_ARG);
  assert(A.rows == 2 && A.cols == 3);
  matrix_free(&A);
  puts("Passed TestCreate");
}

static void TestFree(void) {
  Matrix A = {0};
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  matrix_free(&A);
  assert(A.data == NULL && A.rows == 0 && A.cols == 0);
  matrix_free(&A);
  matrix_free(NULL);
  puts("Passed TestFree");
}

static void TestSetGet(void) {
  Matrix A = {0};
  double value = 123.0;
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  assert(matrix_set(NULL, 0, 0, 1.0) == MATRIX_ERR_NULL_PTR);
  assert(matrix_set(&A, 0, 0, 1.25) == MATRIX_OK);
  assert(matrix_set(&A, 1, 1, -2.5) == MATRIX_OK);
  assert(matrix_set(&A, 2, 0, 7.0) == MATRIX_ERR_INDEX);
  assert(matrix_set(&A, 0, 2, 7.0) == MATRIX_ERR_INDEX);
  assert(matrix_get(&A, 0, 0, &value) == MATRIX_OK);
  Near(value, 1.25);
  assert(matrix_get(&A, 1, 1, &value) == MATRIX_OK);
  Near(value, -2.5);
  value = 123.0;
  assert(matrix_get(&A, 2, 0, &value) == MATRIX_ERR_INDEX);
  Near(value, 123.0); /* failed get leaves the output parameter untouched */
  assert(matrix_get(NULL, 0, 0, &value) == MATRIX_ERR_NULL_PTR);
  assert(matrix_get(&A, 0, 0, NULL) == MATRIX_ERR_NULL_PTR);
  matrix_free(&A);
  puts("Passed TestSetGet");
}

static void TestDeepCopy(void) {
  Matrix A = {0}, B = {0}, WrongShape = {0};
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  assert(matrix_create(&B, 2, 2) == MATRIX_OK);
  assert(matrix_create(&WrongShape, 1, 4) == MATRIX_OK);
  const double values[] = {1.5, -2, 3, 4.25};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_deep_copy(NULL, &B) == MATRIX_ERR_NULL_PTR);
  assert(matrix_deep_copy(&A, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_deep_copy(&A, &A) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_deep_copy(&A, &WrongShape) == MATRIX_ERR_SHAPE);
  assert(matrix_deep_copy(&A, &B) == MATRIX_OK);
  AssertEntries(&B, values, 4);
  B.data[0] = 99;
  Near(A.data[0], 1.5); /* storage is independent */
  matrix_free(&A);
  matrix_free(&B);
  matrix_free(&WrongShape);
  puts("Passed TestDeepCopy");
}

static void TestIdentity(void) {
  Matrix A = {0}, Rect = {0};
  assert(matrix_create(&A, 3, 3) == MATRIX_OK);
  assert(matrix_create(&Rect, 2, 3) == MATRIX_OK);
  for (size_t i = 0; i < 9; ++i) {
    A.data[i] = 7.0;
  }
  assert(matrix_identity(NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_identity(&Rect) == MATRIX_ERR_SHAPE);
  assert(matrix_identity(&A) == MATRIX_OK);
  const double expected[] = {1,0,0, 0,1,0, 0,0,1};
  AssertEntries(&A, expected, 9);
  matrix_free(&A);
  matrix_free(&Rect);
  puts("Passed TestIdentity");
}

static void TestAddSub(void) {
  Matrix A = {0}, B = {0}, C = {0}, WrongShape = {0};
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  assert(matrix_create(&B, 2, 2) == MATRIX_OK);
  assert(matrix_create(&C, 2, 2) == MATRIX_OK);
  assert(matrix_create(&WrongShape, 1, 4) == MATRIX_OK);
  const double av[] = {1.5, -2, 3, 4};
  const double bv[] = {2.5, 5, -1, 0.5};
  memcpy(A.data, av, sizeof(av));
  memcpy(B.data, bv, sizeof(bv));
  assert(matrix_add(NULL, &B, &C) == MATRIX_ERR_NULL_PTR);
  assert(matrix_add(&A, &B, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_add(&A, &WrongShape, &C) == MATRIX_ERR_SHAPE);
  assert(matrix_add(&A, &B, &A) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_add(&A, &B, &C) == MATRIX_OK);
  const double sum[] = {4, 3, 2, 4.5};
  AssertEntries(&C, sum, 4);
  assert(matrix_sub(&A, &B, &C) == MATRIX_OK);
  const double difference[] = {-1, -7, 4, 3.5};
  AssertEntries(&C, difference, 4);
  assert(matrix_sub(&A, &WrongShape, &C) == MATRIX_ERR_SHAPE);
  assert(matrix_sub(&A, &B, &B) == MATRIX_ERR_INVALID_ARG);
  matrix_free(&A);
  matrix_free(&B);
  matrix_free(&C);
  matrix_free(&WrongShape);
  puts("Passed TestAddSub");
}

static void TestScalarMul(void) {
  Matrix A = {0}, B = {0}, WrongShape = {0};
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  assert(matrix_create(&B, 2, 2) == MATRIX_OK);
  assert(matrix_create(&WrongShape, 1, 4) == MATRIX_OK);
  const double values[] = {1.5, -2, 0, 4};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_scalar_mul(NULL, 2, &B) == MATRIX_ERR_NULL_PTR);
  assert(matrix_scalar_mul(&A, 2, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_scalar_mul(&A, 2, &WrongShape) == MATRIX_ERR_SHAPE);
  assert(matrix_scalar_mul(&A, 2, &A) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_scalar_mul(&A, -0.5, &B) == MATRIX_OK);
  const double expected[] = {-0.75, 1, 0, -2};
  AssertEntries(&B, expected, 4);
  matrix_free(&A);
  matrix_free(&B);
  matrix_free(&WrongShape);
  puts("Passed TestScalarMul");
}

static void TestTranspose(void) {
  Matrix A = {0}, T = {0}, WrongShape = {0};
  assert(matrix_create(&A, 2, 3) == MATRIX_OK);
  assert(matrix_create(&T, 3, 2) == MATRIX_OK);
  assert(matrix_create(&WrongShape, 2, 3) == MATRIX_OK);
  const double values[] = {1, 2, 3, 4, 5, 6};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_transpose(NULL, &T) == MATRIX_ERR_NULL_PTR);
  assert(matrix_transpose(&A, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_transpose(&A, &A) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_transpose(&A, &WrongShape) == MATRIX_ERR_SHAPE);
  assert(matrix_transpose(&A, &T) == MATRIX_OK);
  const double expected[] = {1, 4, 2, 5, 3, 6};
  AssertEntries(&T, expected, 6);
  matrix_free(&A);
  matrix_free(&T);
  matrix_free(&WrongShape);
  puts("Passed TestTranspose");
}

static void TestMultiply(void) {
  Matrix A = {0}, B = {0}, C = {0}, WrongShape = {0};
  assert(matrix_create(&A, 2, 3) == MATRIX_OK);
  assert(matrix_create(&B, 3, 2) == MATRIX_OK);
  assert(matrix_create(&C, 2, 2) == MATRIX_OK);
  assert(matrix_create(&WrongShape, 2, 3) == MATRIX_OK);
  const double av[] = {1, 2, 3, 4, 5, 6};
  const double bv[] = {7, 8, 9, 10, 11, 12};
  memcpy(A.data, av, sizeof(av));
  memcpy(B.data, bv, sizeof(bv));
  assert(matrix_mul(NULL, &B, &C) == MATRIX_ERR_NULL_PTR);
  assert(matrix_mul(&A, &B, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_mul(&A, &B, &WrongShape) == MATRIX_ERR_SHAPE);
  assert(matrix_mul(&A, &B, &A) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_mul(&A, &B, &C) == MATRIX_OK);
  const double product[] = {58, 64, 139, 154};
  AssertEntries(&C, product, 4);
  /* Same input may appear twice, provided the output is a separate matrix. */
  Matrix Square = {0}, SquareOut = {0};
  assert(matrix_create(&Square, 2, 2) == MATRIX_OK);
  assert(matrix_create(&SquareOut, 2, 2) == MATRIX_OK);
  const double square[] = {1, 2, 3, 4};
  memcpy(Square.data, square, sizeof(square));
  assert(matrix_mul(&Square, &Square, &SquareOut) == MATRIX_OK);
  const double square_product[] = {7, 10, 15, 22};
  AssertEntries(&SquareOut, square_product, 4);
  matrix_free(&Square);
  matrix_free(&SquareOut);
  matrix_free(&A);
  matrix_free(&B);
  matrix_free(&C);
  matrix_free(&WrongShape);
  puts("Passed TestMultiply");
}

static void TestDeterminant2x2(void) {
  Matrix A = {0};
  double det = 123.0;
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  const double values[] = {4, 7, 2, 6};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_det(NULL, &det) == MATRIX_ERR_NULL_PTR);
  assert(matrix_det(&A, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_det(&A, &det) == MATRIX_OK);
  Near(det, 10.0);

  /* Row exchange changes the determinant sign. */
  const double pivot_values[] = {0, 1, 1, 0};
  memcpy(A.data, pivot_values, sizeof(pivot_values));
  assert(matrix_det(&A, &det) == MATRIX_OK);
  Near(det, -1.0);
  matrix_free(&A);
  puts("Passed TestDeterminant2x2");
}

static void TestDeterminant3x3(void) {
  Matrix A = {0}, Rect = {0};
  double det;
  assert(matrix_create(&A, 3, 3) == MATRIX_OK);
  assert(matrix_create(&Rect, 2, 3) == MATRIX_OK);
  const double values[] = {2, 1, -1, 0, 3, 2, 0, 0, 4};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_det(&A, &det) == MATRIX_OK);
  Near(det, 24.0);
  assert(matrix_det(&Rect, &det) == MATRIX_ERR_SHAPE);
  matrix_free(&A);
  matrix_free(&Rect);
  puts("Passed TestDeterminant3x3");
}

static void TestDeterminant4x4(void) {
  Matrix A = {0};
  double det;
  assert(matrix_create(&A, 4, 4) == MATRIX_OK);
  const double values[] = {2,1,0,0, 0,3,1,0, 0,0,4,1, 0,0,0,5};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_det(&A, &det) == MATRIX_OK);
  Near(det, 120.0);
  matrix_free(&A);
  puts("Passed TestDeterminant4x4");
}

static void TestDeterminantSingular(void) {
  Matrix A = {0};
  double det;
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  const double singular2[] = {1, 2, 2, 4};
  memcpy(A.data, singular2, sizeof(singular2));
  assert(matrix_det(&A, &det) == MATRIX_OK);
  Near(det, 0.0);

  matrix_free(&A);
  assert(matrix_create(&A, 3, 3) == MATRIX_OK);
  const double singular3[] = {1,2,3, 2,4,6, 0,1,1};
  memcpy(A.data, singular3, sizeof(singular3));
  assert(matrix_det(&A, &det) == MATRIX_OK);
  Near(det, 0.0);
  matrix_free(&A);
  puts("Passed TestDeterminantSingular");
}

static void TestInverse2x2(void) {
  Matrix A = {0}, Inv = {0}, Rect = {0}, Product = {0};
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  assert(matrix_create(&Inv, 2, 2) == MATRIX_OK);
  assert(matrix_create(&Rect, 2, 3) == MATRIX_OK);
  assert(matrix_create(&Product, 2, 2) == MATRIX_OK);
  const double values[] = {4, 7, 2, 6};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_inv(NULL, &Inv) == MATRIX_ERR_NULL_PTR);
  assert(matrix_inv(&A, NULL) == MATRIX_ERR_NULL_PTR);
  assert(matrix_inv(&A, &A) == MATRIX_ERR_INVALID_ARG);
  assert(matrix_inv(&A, &Rect) == MATRIX_ERR_SHAPE);
  assert(matrix_inv(&A, &Inv) == MATRIX_OK);
  const double expected[] = {0.6, -0.7, -0.2, 0.4};
  AssertEntries(&Inv, expected, 4);
  assert(matrix_mul(&A, &Inv, &Product) == MATRIX_OK);
  const double identity[] = {1, 0, 0, 1};
  AssertEntries(&Product, identity, 4);
  matrix_free(&A);
  matrix_free(&Inv);
  matrix_free(&Rect);
  matrix_free(&Product);
  puts("Passed TestInverse2x2");
}

static void TestInverse3x3(void) {
  Matrix A = {0}, Inv = {0}, Product = {0};
  assert(matrix_create(&A, 3, 3) == MATRIX_OK);
  assert(matrix_create(&Inv, 3, 3) == MATRIX_OK);
  assert(matrix_create(&Product, 3, 3) == MATRIX_OK);
  const double values[] = {1,2,0, 0,1,3, 0,0,2};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_inv(&A, &Inv) == MATRIX_OK);
  const double expected[] = {1,-2,3, 0,1,-1.5, 0,0,0.5};
  AssertEntries(&Inv, expected, 9);
  assert(matrix_mul(&A, &Inv, &Product) == MATRIX_OK);
  const double identity[] = {1,0,0, 0,1,0, 0,0,1};
  AssertEntries(&Product, identity, 9);
  matrix_free(&A);
  matrix_free(&Inv);
  matrix_free(&Product);
  puts("Passed TestInverse3x3");
}

static void TestInverse4x4(void) {
  Matrix A = {0}, Inv = {0}, Product = {0};
  assert(matrix_create(&A, 4, 4) == MATRIX_OK);
  assert(matrix_create(&Inv, 4, 4) == MATRIX_OK);
  assert(matrix_create(&Product, 4, 4) == MATRIX_OK);
  const double values[] = {2,1,0,0, 0,3,1,0, 0,0,4,1, 0,0,0,5};
  memcpy(A.data, values, sizeof(values));
  assert(matrix_inv(&A, &Inv) == MATRIX_OK);
  const double expected[] = {
    0.5, -1.0/6.0, 1.0/24.0, -1.0/120.0,
    0, 1.0/3.0, -1.0/12.0, 1.0/60.0,
    0, 0, 0.25, -0.05,
    0, 0, 0, 0.2
  };
  AssertEntries(&Inv, expected, 16);
  assert(matrix_mul(&A, &Inv, &Product) == MATRIX_OK);
  const double identity[] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
  AssertEntries(&Product, identity, 16);
  matrix_free(&A);
  matrix_free(&Inv);
  matrix_free(&Product);
  puts("Passed TestInverse4x4");
}

static void TestInverseSingular(void) {
  Matrix A = {0}, Inv = {0};
  assert(matrix_create(&A, 2, 2) == MATRIX_OK);
  assert(matrix_create(&Inv, 2, 2) == MATRIX_OK);
  const double singular2[] = {1, 2, 2, 4};
  const double sentinel[] = {11, 12, 13, 14};
  memcpy(A.data, singular2, sizeof(singular2));
  memcpy(Inv.data, sentinel, sizeof(sentinel));
  assert(matrix_inv(&A, &Inv) == MATRIX_ERR_SINGULAR);
  AssertEntries(&Inv, sentinel, 4); /* output remains unchanged on failure */

  matrix_free(&A);
  matrix_free(&Inv);
  assert(matrix_create(&A, 3, 3) == MATRIX_OK);
  assert(matrix_create(&Inv, 3, 3) == MATRIX_OK);
  const double singular3[] = {1,2,3, 2,4,6, 0,1,1};
  memcpy(A.data, singular3, sizeof(singular3));
  assert(matrix_inv(&A, &Inv) == MATRIX_ERR_SINGULAR);
  matrix_free(&A);
  matrix_free(&Inv);
  puts("Passed TestInverseSingular");
}

int main(void) {
  TestStatusStr();
  TestCreate();
  TestFree();
  TestSetGet();
  TestDeepCopy();
  TestIdentity();
  TestAddSub();
  TestScalarMul();
  TestTranspose();
  TestMultiply();
  TestDeterminant2x2();
  TestDeterminant3x3();
  TestDeterminant4x4();
  TestDeterminantSingular();
  TestInverse2x2();
  TestInverse3x3();
  TestInverse4x4();
  TestInverseSingular();
  puts("\nAll matrix tests passed!");
  return 0;
}


