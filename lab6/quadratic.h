#ifndef QUADRATIC_H
#define QUADRATIC_H

#include "complex.h"

// The equation a x^2 + b x + c = 0. We always assume a != 0.
typedef struct {
  double a, b, c;
} QuadraticEquation;

// The real roots of a quadratic equation.
// count is the number of DIFFERENT real roots: 0, 1 or 2.
//   count == 2: x1 < x2
//   count == 1: x1 == x2 == the (double) root
//   count == 0: no real roots; set x1 = x2 = 0
typedef struct {
  int count;
  double x1, x2;
} QuadraticRealRoots;

// The complex roots of a quadratic equation.
// There are always exactly 2 complex roots (a double root appears twice).
typedef struct {
  Complex x1, x2;
} QuadraticComplexRoots;

// Returns the real roots of eq.
// Let D = b^2 - 4ac be the discriminant:
//   D > 0  -> two real roots
//   D == 0 -> one double root (compare with fabs(D) < EPS, not D == 0)
//   D < 0  -> no real roots
QuadraticRealRoots quadratic_real_roots(QuadraticEquation eq);

// Returns the two complex roots of eq:
//   x1 = (-b + sqrt(D)) / (2a),  x2 = (-b - sqrt(D)) / (2a)
// where sqrt(D) is complex_sqrt from complex.h.
// No case analysis is needed: the same formula works for every D.
QuadraticComplexRoots quadratic_complex_roots(QuadraticEquation eq);

#endif
