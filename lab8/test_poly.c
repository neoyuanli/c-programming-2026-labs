#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "poly.h"

static int double_equals(double a, double b) {
  return fabs(a - b) < 1e-6;
}

// Returns 1 if poly has the given degree and coefficients expected[0..degree].
static int poly_equals(const Polynomial *poly, const double expected[], int degree) {
  if (poly->degree != degree) {
    return 0;
  }
  for (int i = 0; i <= degree; i++) {
    if (!double_equals(poly->coefficients[i], expected[i])) {
      return 0;
    }
  }
  return 1;
}

// Builds the polynomial from coefficients[0..degree], finds its roots, and
// checks that they are exactly expected[0..expected_count-1], in this order.
// It also checks that the polynomial itself was not changed.
static void check_roots(const double coefficients[], int degree,
                        const double expected[], int expected_count) {
  double roots[10];
  int count = -1;
  Polynomial p;
  polynomial_init(&p);
  polynomial_from_array(coefficients, degree, &p);

  assert(polynomial_find_roots(&p, roots, &count) == POLY_OK);
  assert(count == expected_count);
  for (int i = 0; i < expected_count; i++) {
    assert(double_equals(roots[i], expected[i]));
  }
  assert(poly_equals(&p, coefficients, degree));

  polynomial_free(&p);
}

// ======================================================================
// Tests for the given functions (they pass before you write any code)
// ======================================================================

void test_polynomial_from_array() {
  // 0x^3 + 0x^2 + 2x + 1 is stored as 2x + 1 (degree 1)
  double coefficients[] = {1, 2, 0, 0};
  double expected[] = {1, 2};
  Polynomial p;
  polynomial_init(&p);

  assert(polynomial_from_array(coefficients, 3, &p) == POLY_OK);
  assert(poly_equals(&p, expected, 1));
  assert(polynomial_from_array(coefficients, -1, &p) == POLY_INVALID_ARGUMENT);
  assert(polynomial_from_array(NULL, 1, &p) == POLY_INVALID_ARGUMENT);

  polynomial_free(&p);
  printf("Passed %s\n", __func__);
}

void test_polynomial_evaluate() {
  // p = 3x^3 - x + 5: p(0) = 5, p(2) = 27, p(-1) = 3; the zero polynomial is 0
  double coefficients[] = {5, -1, 0, 3};
  Polynomial p, zero;
  polynomial_init(&p);
  polynomial_init(&zero);
  polynomial_from_array(coefficients, 3, &p);

  assert(double_equals(polynomial_evaluate(&p, 0), 5));
  assert(double_equals(polynomial_evaluate(&p, 2), 27));
  assert(double_equals(polynomial_evaluate(&p, -1), 3));
  assert(double_equals(polynomial_evaluate(&zero, 7), 0));

  polynomial_free(&p);
  polynomial_free(&zero);
  printf("Passed %s\n", __func__);
}

void test_polynomial_add() {
  // (3x^3 - x + 5) + (x - 1) = 3x^3 + 4
  double p_coefficients[] = {5, -1, 0, 3};
  double q_coefficients[] = {-1, 1};
  double expected[] = {4, 0, 0, 3};
  Polynomial p, q, sum;
  polynomial_init(&p);
  polynomial_init(&q);
  polynomial_init(&sum);
  polynomial_from_array(p_coefficients, 3, &p);
  polynomial_from_array(q_coefficients, 1, &q);

  assert(polynomial_add(&p, &q, &sum) == POLY_OK);
  assert(poly_equals(&sum, expected, 3));

  polynomial_free(&p);
  polynomial_free(&q);
  polynomial_free(&sum);
  printf("Passed %s\n", __func__);
}

void test_polynomial_subtract() {
  // (x^2 + 1) - (x^2 + x) = -x + 1   (the x^2 terms cancel)
  // p - p = 0                        (the zero polynomial has degree 0)
  double p_coefficients[] = {1, 0, 1};
  double q_coefficients[] = {0, 1, 1};
  double expected[] = {1, -1};
  double zero[] = {0};
  Polynomial p, q, difference;
  polynomial_init(&p);
  polynomial_init(&q);
  polynomial_init(&difference);
  polynomial_from_array(p_coefficients, 2, &p);
  polynomial_from_array(q_coefficients, 2, &q);

  assert(polynomial_subtract(&p, &q, &difference) == POLY_OK);
  assert(poly_equals(&difference, expected, 1));
  assert(polynomial_subtract(&p, &p, &difference) == POLY_OK);
  assert(poly_equals(&difference, zero, 0));

  polynomial_free(&p);
  polynomial_free(&q);
  polynomial_free(&difference);
  printf("Passed %s\n", __func__);
}

void test_polynomial_multiply() {
  // (x - 1)(x + 1) = x^2 - 1
  // (x - 1) * 0 = 0
  double p_coefficients[] = {-1, 1};
  double q_coefficients[] = {1, 1};
  double expected[] = {-1, 0, 1};
  double zero_coefficients[] = {0};
  Polynomial p, q, zero, product;
  polynomial_init(&p);
  polynomial_init(&q);
  polynomial_init(&zero);
  polynomial_init(&product);
  polynomial_from_array(p_coefficients, 1, &p);
  polynomial_from_array(q_coefficients, 1, &q);

  assert(polynomial_multiply(&p, &q, &product) == POLY_OK);
  assert(poly_equals(&product, expected, 2));
  assert(polynomial_multiply(&p, &zero, &product) == POLY_OK);
  assert(poly_equals(&product, zero_coefficients, 0));

  polynomial_free(&p);
  polynomial_free(&q);
  polynomial_free(&zero);
  polynomial_free(&product);
  printf("Passed %s\n", __func__);
}

void test_polynomial_derivative() {
  // (3x^3 - x + 5)' = 9x^2 - 1
  // (7)' = 0
  double p_coefficients[] = {5, -1, 0, 3};
  double c_coefficients[] = {7};
  double expected[] = {-1, 0, 9};
  double zero[] = {0};
  Polynomial p, c, derivative;
  polynomial_init(&p);
  polynomial_init(&c);
  polynomial_init(&derivative);
  polynomial_from_array(p_coefficients, 3, &p);
  polynomial_from_array(c_coefficients, 0, &c);

  assert(polynomial_derivative(&p, &derivative) == POLY_OK);
  assert(poly_equals(&derivative, expected, 2));
  assert(polynomial_derivative(&c, &derivative) == POLY_OK);
  assert(poly_equals(&derivative, zero, 0));

  polynomial_free(&p);
  polynomial_free(&c);
  polynomial_free(&derivative);
  printf("Passed %s\n", __func__);
}

void test_output_same_as_input() {
  // the output may be one of the inputs: p = p + q, then p = p * p, then p = p'
  double p_coefficients[] = {1, 1};      // x + 1
  double q_coefficients[] = {-2};        // -2
  double expected1[] = {-1, 1};          // x - 1
  double expected2[] = {1, -2, 1};       // (x - 1)^2 = x^2 - 2x + 1
  double expected3[] = {-2, 2};          // 2x - 2
  Polynomial p, q;
  polynomial_init(&p);
  polynomial_init(&q);
  polynomial_from_array(p_coefficients, 1, &p);
  polynomial_from_array(q_coefficients, 0, &q);

  assert(polynomial_add(&p, &q, &p) == POLY_OK);
  assert(poly_equals(&p, expected1, 1));
  assert(polynomial_multiply(&p, &p, &p) == POLY_OK);
  assert(poly_equals(&p, expected2, 2));
  assert(polynomial_derivative(&p, &p) == POLY_OK);
  assert(poly_equals(&p, expected3, 1));

  polynomial_free(&p);
  polynomial_free(&q);
  printf("Passed %s\n", __func__);
}

void test_arithmetic_errors() {
  Polynomial p;
  polynomial_init(&p);

  assert(polynomial_add(&p, NULL, &p) == POLY_INVALID_ARGUMENT);
  assert(polynomial_subtract(NULL, &p, &p) == POLY_INVALID_ARGUMENT);
  assert(polynomial_multiply(&p, &p, NULL) == POLY_INVALID_ARGUMENT);
  assert(polynomial_derivative(NULL, &p) == POLY_INVALID_ARGUMENT);

  polynomial_free(&p);
  printf("Passed %s\n", __func__);
}

// ======================================================================
// Tests for polynomial_find_roots (the function you write)
// ======================================================================

void test_find_roots_errors() {
  double coefficients[] = {-1, 1};       // x - 1
  double zero_coefficients[] = {0, 0, 0};
  double roots[2];
  int count;
  Polynomial p, zero1, zero2;
  polynomial_init(&p);
  polynomial_init(&zero1);               // after init, zero1 is the zero polynomial
  polynomial_init(&zero2);
  polynomial_from_array(coefficients, 1, &p);
  polynomial_from_array(zero_coefficients, 2, &zero2);   // 0x^2 + 0x + 0 is also 0

  // NULL pointers
  assert(polynomial_find_roots(NULL, roots, &count) == POLY_INVALID_ARGUMENT);
  assert(polynomial_find_roots(&p, NULL, &count) == POLY_INVALID_ARGUMENT);
  assert(polynomial_find_roots(&p, roots, NULL) == POLY_INVALID_ARGUMENT);
  // the zero polynomial: every x is a root
  assert(polynomial_find_roots(&zero1, roots, &count) == POLY_ZERO_POLYNOMIAL);
  assert(polynomial_find_roots(&zero2, roots, &count) == POLY_ZERO_POLYNOMIAL);

  polynomial_free(&p);
  polynomial_free(&zero1);
  polynomial_free(&zero2);
  printf("Passed %s\n", __func__);
}

void test_find_roots_constant() {
  // a nonzero constant has no roots
  double c1[] = {7};
  double c2[] = {-0.5};
  check_roots(c1, 0, NULL, 0);
  check_roots(c2, 0, NULL, 0);
  printf("Passed %s\n", __func__);
}

void test_find_roots_linear() {
  double p1[] = {-4, 2};        // 2x - 4        -> 2
  double r1[] = {2};
  double p2[] = {3, -1};        // -x + 3        -> 3
  double r2[] = {3};
  double p3[] = {0, 5};         // 5x            -> 0
  double r3[] = {0};
  double p4[] = {1, 3};         // 3x + 1        -> -1/3
  double r4[] = {-1.0 / 3};
  check_roots(p1, 1, r1, 1);
  check_roots(p2, 1, r2, 1);
  check_roots(p3, 1, r3, 1);
  check_roots(p4, 1, r4, 1);
  printf("Passed %s\n", __func__);
}

void test_find_roots_quadratic() {
  double p1[] = {2, -3, 1};     // x^2 - 3x + 2 = (x - 1)(x - 2)  -> 1, 2
  double r1[] = {1, 2};
  double p2[] = {-2, 0, 1};     // x^2 - 2                        -> -sqrt(2), sqrt(2)
  double r2[] = {-sqrt(2), sqrt(2)};
  double p3[] = {1, 0, 1};      // x^2 + 1                        -> none
  double p4[] = {1, -3, 2};     // 2x^2 - 3x + 1 = (2x - 1)(x - 1) -> 0.5, 1
  double r4[] = {0.5, 1};
  double p5[] = {4, 0, -1};     // -x^2 + 4 (leading coefficient < 0) -> -2, 2
  double r5[] = {-2, 2};
  double p6[] = {0, 1, 1};      // x^2 + x = x (x + 1)            -> -1, 0
  double r6[] = {-1, 0};
  double p7[] = {-1, -1, 1};    // x^2 - x - 1                    -> (1 - sqrt5)/2, (1 + sqrt5)/2
  double r7[] = {(1 - sqrt(5)) / 2, (1 + sqrt(5)) / 2};
  double p8[] = {3, 2, 1};      // x^2 + 2x + 3 (minimum value 2) -> none
  check_roots(p1, 2, r1, 2);
  check_roots(p2, 2, r2, 2);
  check_roots(p3, 2, NULL, 0);
  check_roots(p4, 2, r4, 2);
  check_roots(p5, 2, r5, 2);
  check_roots(p6, 2, r6, 2);
  check_roots(p7, 2, r7, 2);
  check_roots(p8, 2, NULL, 0);
  printf("Passed %s\n", __func__);
}

void test_find_roots_cubic() {
  double p1[] = {-6, 11, -6, 1};  // (x - 1)(x - 2)(x - 3)    -> 1, 2, 3
  double r1[] = {1, 2, 3};
  double p2[] = {0, -1, 0, 1};    // x^3 - x = (x + 1) x (x - 1) -> -1, 0, 1
  double r2[] = {-1, 0, 1};
  double p3[] = {-2, 0, 0, 1};    // x^3 - 2 (no critical point in between) -> cbrt(2)
  double r3[] = {cbrt(2)};
  double p4[] = {1, 1, 0, 1};     // x^3 + x + 1 (p' > 0, no critical points) -> one root
  double r4[] = {-0.6823278038280193};
  double p5[] = {6, -11, 6, -1};  // -(x - 1)(x - 2)(x - 3)   -> 1, 2, 3
  double r5[] = {1, 2, 3};
  double p6[] = {-1, 0, -3, 1};   // x^3 - 3x^2 - 1 (two critical points, one root) -> about 3.1038
  double r6[] = {3.1038034027355366};
  check_roots(p1, 3, r1, 3);
  check_roots(p2, 3, r2, 3);
  check_roots(p3, 3, r3, 1);
  check_roots(p4, 3, r4, 1);
  check_roots(p5, 3, r5, 3);
  check_roots(p6, 3, r6, 1);
  printf("Passed %s\n", __func__);
}

void test_find_roots_multiple_roots() {
  // a multiple root is listed only once
  double p1[] = {1, -2, 1};          // (x - 1)^2                -> 1
  double r1[] = {1};
  double p2[] = {0, 0, 1};           // x^2                      -> 0
  double r2[] = {0};
  double p3[] = {2, -3, 0, 1};       // (x - 1)^2 (x + 2)        -> -2, 1
  double r3[] = {-2, 1};
  double p4[] = {-8, 12, -6, 1};     // (x - 2)^3                -> 2
  double r4[] = {2};
  double p5[] = {1, 0, -2, 0, 1};    // (x - 1)^2 (x + 1)^2      -> -1, 1
  double r5[] = {-1, 1};
  double p6[] = {0, 0, 0, 0, 1};     // x^4                      -> 0
  double r6[] = {0};
  double p7[] = {0, 0, -1, 1};       // x^2 (x - 1)              -> 0, 1
  double r7[] = {0, 1};
  check_roots(p1, 2, r1, 1);
  check_roots(p2, 2, r2, 1);
  check_roots(p3, 3, r3, 2);
  check_roots(p4, 3, r4, 1);
  check_roots(p5, 4, r5, 2);
  check_roots(p6, 4, r6, 1);
  check_roots(p7, 3, r7, 2);
  printf("Passed %s\n", __func__);
}

void test_find_roots_higher_degree() {
  double p1[] = {4, 0, -5, 0, 1};       // (x^2 - 1)(x^2 - 4)       -> -2, -1, 1, 2
  double r1[] = {-2, -1, 1, 2};
  double p2[] = {1, 0, 0, 0, 1};        // x^4 + 1                  -> none
  double p3[] = {0, 4, 0, -5, 0, 1};    // (x+2)(x+1)x(x-1)(x-2)    -> -2, -1, 0, 1, 2
  double r3[] = {-2, -1, 0, 1, 2};
  double p4[] = {720, -1764, 1624, -735, 175, -21, 1};  // (x-1)(x-2)...(x-6) -> 1..6
  double r4[] = {1, 2, 3, 4, 5, 6};
  double p5[] = {-1, 0, 0, 0, 0, 1};    // x^5 - 1                  -> 1
  double r5[] = {1};
  double p6[] = {4, 0, -3, 0, 1};       // x^4 - 3x^2 + 4 (minimum value 1.75) -> none
  check_roots(p1, 4, r1, 4);
  check_roots(p2, 4, NULL, 0);
  check_roots(p3, 5, r3, 5);
  check_roots(p4, 6, r4, 6);
  check_roots(p5, 5, r5, 1);
  check_roots(p6, 4, NULL, 0);
  printf("Passed %s\n", __func__);
}

void test_find_roots_hard_cases() {
  double p1[] = {-10000, 0, 1};         // x^2 - 10000              -> -100, 100 (large roots)
  double r1[] = {-100, 100};
  double p2[] = {1.001, -2.001, 1};     // (x - 1)(x - 1.001)       -> 1, 1.001 (close roots)
  double r2[] = {1, 1.001};
  double p3[] = {-0.0001, 0, 1};        // x^2 - 0.0001             -> -0.01, 0.01 (small roots)
  double r3[] = {-0.01, 0.01};
  double p4[] = {-1, 1, 0, 0, 0, 0, 0, 1};  // x^7 + x - 1 (only one real root) -> about 0.7965
  double r4[] = {0.7965443541284531};
  check_roots(p1, 2, r1, 2);
  check_roots(p2, 2, r2, 2);
  check_roots(p3, 2, r3, 2);
  check_roots(p4, 7, r4, 1);
  printf("Passed %s\n", __func__);
}

int main() {
  // the given functions
  test_polynomial_from_array();
  test_polynomial_evaluate();
  test_polynomial_add();
  test_polynomial_subtract();
  test_polynomial_multiply();
  test_polynomial_derivative();
  test_output_same_as_input();
  test_arithmetic_errors();
  // polynomial_find_roots
  test_find_roots_errors();
  test_find_roots_constant();
  test_find_roots_linear();
  test_find_roots_quadratic();
  test_find_roots_cubic();
  test_find_roots_multiple_roots();
  test_find_roots_higher_degree();
  test_find_roots_hard_cases();
  printf("\nAll tests passed!\n");
  return 0;
}
