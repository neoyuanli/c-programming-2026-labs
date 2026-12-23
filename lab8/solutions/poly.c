#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../poly.h"

// Read poly.h first: it describes what each function should do.

// ======================================================================
// Helpers used inside this file
// ======================================================================

// Coefficient of x^power; positions that were never allocated count as 0.
static double coefficient_of(const Polynomial *poly, int power) {
  return power < poly->capacity ? poly->coefficients[power] : 0.0;
}

// Make *result a new zero polynomial of the given degree (all coefficients 0).
// result must NOT own an array yet (it is overwritten, not freed).
static PolyStatus allocate_zero(int degree, Polynomial *result) {
  result->coefficients = calloc(degree + 1, sizeof(double));
  if (result->coefficients == NULL) {
    return POLY_OUT_OF_MEMORY;
  }
  result->degree = degree;
  result->capacity = degree + 1;
  return POLY_OK;
}

// Remove zero leading terms, e.g. 0x^2 + 3x + 1 becomes 3x + 1.
static void normalize(Polynomial *poly) {
  while (poly->degree > 0 && fabs(poly->coefficients[poly->degree]) < EPS) {
    poly->coefficients[poly->degree] = 0;
    poly->degree--;
  }
}

// Move source into target: free target's old array, take over source's array.
// Call it at the very end, after the inputs are no longer read; then it is
// safe even if target is also one of the inputs.
static void move_into(Polynomial *target, Polynomial *source) {
  free(target->coefficients);
  *target = *source;
  polynomial_init(source);
}

// Returns 1 if poly is the zero polynomial.
static int is_zero(const Polynomial *poly) {
  return poly->degree == 0 && fabs(coefficient_of(poly, 0)) < EPS;
}

// ======================================================================
// Basic functions
// ======================================================================

void polynomial_init(Polynomial *poly) {
  poly->degree = 0;
  poly->capacity = 0;
  poly->coefficients = NULL;
}

void polynomial_free(Polynomial *poly) {
  free(poly->coefficients);
  polynomial_init(poly);
}

PolyStatus polynomial_from_array(const double coefficients[], int degree,
                                 Polynomial *result) {
  Polynomial created;
  if (coefficients == NULL || result == NULL || degree < 0) {
    return POLY_INVALID_ARGUMENT;
  }
  if (allocate_zero(degree, &created) != POLY_OK) {
    return POLY_OUT_OF_MEMORY;
  }
  for (int i = 0; i <= degree; i++) {
    created.coefficients[i] = coefficients[i];
  }
  normalize(&created);
  move_into(result, &created);
  return POLY_OK;
}

double polynomial_evaluate(const Polynomial *poly, double x) {
  double value = 0;
  for (int i = poly->degree; i >= 0; i--) {
    value = value * x + coefficient_of(poly, i);
  }
  return value;
}

void polynomial_print(const Polynomial *poly) {
  int is_first_term = 1;
  for (int i = poly->degree; i >= 0; i--) {
    double coefficient = coefficient_of(poly, i);
    if (fabs(coefficient) < EPS && !(i == 0 && is_first_term)) {
      continue;
    }
    if (!is_first_term) {
      printf(coefficient < 0 ? " - " : " + ");
    } else if (coefficient < 0) {
      printf("-");
    }
    coefficient = fabs(coefficient);
    if (coefficient != 1 || i == 0) {
      printf("%g", coefficient);
    }
    if (i >= 1) printf("x");
    if (i >= 2) printf("^%d", i);
    is_first_term = 0;
  }
  printf("\n");
}

const char *poly_status_message(PolyStatus status) {
  switch (status) {
  case POLY_OK:               return "ok";
  case POLY_OUT_OF_MEMORY:    return "out of memory";
  case POLY_INVALID_ARGUMENT: return "invalid argument";
  case POLY_ZERO_POLYNOMIAL:  return "zero polynomial";
  }
  return "unknown error";
}

// ======================================================================
// Arithmetic
// Every function follows the same pattern:
//   1. check the pointer arguments (NULL -> POLY_INVALID_ARGUMENT)
//   2. allocate_zero(...) a local Polynomial for the answer
//   3. fill in its coefficients, using coefficient_of(...)
//   4. normalize(...) it, then move_into(result, ...) and return POLY_OK
// ======================================================================

// result = a + sign * b, shared by add and subtract
static PolyStatus add_scaled(const Polynomial *a, const Polynomial *b, double sign,
                             Polynomial *result) {
  int degree;
  Polynomial sum;
  if (a == NULL || b == NULL || result == NULL) {
    return POLY_INVALID_ARGUMENT;
  }
  degree = a->degree > b->degree ? a->degree : b->degree;
  if (allocate_zero(degree, &sum) != POLY_OK) {
    return POLY_OUT_OF_MEMORY;
  }
  for (int i = 0; i <= degree; i++) {
    sum.coefficients[i] = coefficient_of(a, i) + sign * coefficient_of(b, i);
  }
  normalize(&sum);
  move_into(result, &sum);
  return POLY_OK;
}

PolyStatus polynomial_add(const Polynomial *a, const Polynomial *b,
                          Polynomial *result) {
  return add_scaled(a, b, 1.0, result);
}

PolyStatus polynomial_subtract(const Polynomial *a, const Polynomial *b,
                               Polynomial *result) {
  return add_scaled(a, b, -1.0, result);
}

PolyStatus polynomial_multiply(const Polynomial *a, const Polynomial *b,
                               Polynomial *result) {
  Polynomial product;
  if (a == NULL || b == NULL || result == NULL) {
    return POLY_INVALID_ARGUMENT;
  }
  if (allocate_zero(a->degree + b->degree, &product) != POLY_OK) {
    return POLY_OUT_OF_MEMORY;
  }
  // the coefficient of x^(i+j) gets a[i] * b[j]
  for (int i = 0; i <= a->degree; i++) {
    for (int j = 0; j <= b->degree; j++) {
      product.coefficients[i + j] += coefficient_of(a, i) * coefficient_of(b, j);
    }
  }
  normalize(&product);
  move_into(result, &product);
  return POLY_OK;
}

PolyStatus polynomial_derivative(const Polynomial *poly, Polynomial *result) {
  Polynomial derivative;
  int degree;
  if (poly == NULL || result == NULL) {
    return POLY_INVALID_ARGUMENT;
  }
  degree = poly->degree > 0 ? poly->degree - 1 : 0;
  if (allocate_zero(degree, &derivative) != POLY_OK) {
    return POLY_OUT_OF_MEMORY;
  }
  // (c x^i)' = i c x^(i-1)
  for (int i = 1; i <= poly->degree; i++) {
    derivative.coefficients[i - 1] = i * coefficient_of(poly, i);
  }
  normalize(&derivative);
  move_into(result, &derivative);
  return POLY_OK;
}

// ======================================================================
// Finding roots
// ======================================================================

// Bisection method (as in Lab 6).
// Finds the root of p in [low, high]; p(low) and p(high) must have different signs.
static double bisect(const Polynomial *p, double low, double high) {
  double f_low = polynomial_evaluate(p, low);
  for (int i = 0; i < 200 && high - low > 1e-14; i++) {
    double mid = (low + high) / 2;
    double f_mid = polynomial_evaluate(p, mid);
    if (f_mid == 0) {
      return mid;
    }
    if ((f_low < 0) == (f_mid < 0)) {    // same sign: the root is in [mid, high]
      low = mid;
      f_low = f_mid;
    } else {                             // the root is in [low, mid]
      high = mid;
    }
  }
  return (low + high) / 2;
}

// Every real root x of p satisfies |x| < root_bound(p) = 1 + max |c[i] / c[degree]|.
// p must not be a constant.
static double root_bound(const Polynomial *p) {
  double leading = p->coefficients[p->degree];
  double m = 0;
  for (int i = 0; i < p->degree; i++) {
    if (fabs(p->coefficients[i] / leading) > m) {
      m = fabs(p->coefficients[i] / leading);
    }
  }
  return m + 1;
}

PolyStatus polynomial_find_roots(const Polynomial *poly, double roots[], int *count) {
  Polynomial derivative;
  double *critical;
  int critical_count;
  double bound, left;
  PolyStatus status;

  if (poly == NULL || roots == NULL || count == NULL) {
    return POLY_INVALID_ARGUMENT;
  }
  if (is_zero(poly)) {
    return POLY_ZERO_POLYNOMIAL;
  }
  if (poly->degree == 0) {               // a nonzero constant has no roots
    *count = 0;
    return POLY_OK;
  }
  if (poly->degree == 1) {               // c0 + c1 x = 0
    roots[0] = -poly->coefficients[0] / poly->coefficients[1] + 0.0;  // + 0.0 turns -0 into 0
    *count = 1;
    return POLY_OK;
  }

  // 1. the critical points: the real roots of poly' (recursion).
  //    poly has degree >= 2, so poly' has degree >= 1 and is not zero.
  polynomial_init(&derivative);
  status = polynomial_derivative(poly, &derivative);
  if (status != POLY_OK) {
    return status;
  }
  critical = malloc(derivative.degree * sizeof(double));
  if (critical == NULL) {
    polynomial_free(&derivative);
    return POLY_OUT_OF_MEMORY;
  }
  status = polynomial_find_roots(&derivative, critical, &critical_count);
  polynomial_free(&derivative);
  if (status != POLY_OK) {
    free(critical);
    return status;
  }

  // 2. walk through -bound < critical[0] < ... < critical[k-1] < bound;
  //    poly is monotonic on each piece, so each piece has at most one root.
  *count = 0;
  bound = root_bound(poly);
  left = -bound;
  for (int i = 0; i <= critical_count; i++) {
    double right = i < critical_count ? critical[i] : bound;
    double f_left = polynomial_evaluate(poly, left);
    double f_right = polynomial_evaluate(poly, right);
    // a sign change inside (left, right): exactly one root there
    if (fabs(f_left) >= EPS && fabs(f_right) >= EPS && (f_left < 0) != (f_right < 0)) {
      roots[(*count)++] = bisect(poly, left, right);
    }
    // a critical point that is also a root (a multiple root, like 1 in (x-1)^2)
    if (i < critical_count && fabs(f_right) < EPS) {
      roots[(*count)++] = right;
    }
    left = right;
  }
  free(critical);
  return POLY_OK;
}
