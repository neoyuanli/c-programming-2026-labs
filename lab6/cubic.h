#ifndef CUBIC_H
#define CUBIC_H

#include "quadratic.h"

// The equation a x^3 + b x^2 + c x + d = 0. We always assume a != 0.
typedef struct {
  double a, b, c, d;
} CubicEquation;

// The real roots of a cubic equation.
// count is the number of DIFFERENT real roots: 1, 2 or 3.
// x[0], ..., x[count - 1] are the roots in increasing order.
// Unused entries of x are set to 0.
typedef struct {
  int count;
  double x[3];
} CubicRealRoots;

// The complex roots of a cubic equation.
// There are always exactly 3 complex roots (a double root appears twice,
// a triple root three times). They may be stored in any order.
typedef struct {
  Complex x[3];
} CubicComplexRoots;

// Returns the real roots of eq (different roots only, in increasing order).
CubicRealRoots cubic_real_roots(CubicEquation eq);

// Returns the three complex roots of eq.
CubicComplexRoots cubic_complex_roots(CubicEquation eq);

#endif
