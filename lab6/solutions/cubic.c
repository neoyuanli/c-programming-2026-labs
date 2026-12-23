#include <math.h>
#include "../cubic.h"

// Read cubic.h first: it describes what each function should do.
// You can use every function from quadratic.h and complex.h
// (finish quadratic.c and complex.c first).
// You may also write your own helper functions in this file.

// Plan: a cubic equation with real coefficients always has a real root r.
//   1. Find r with the bisection method.                     (find_real_root)
//   2. Divide the polynomial by (x - r) to get a quadratic.  (deflate)
//   3. Solve that quadratic with Lab 2 and put its roots together with r.

// Returns the value of a x^3 + b x^2 + c x + d at x.
static double evaluate(CubicEquation eq, double x) {
  return ((eq.a * x + eq.b) * x + eq.c) * x + eq.d;
}

// Returns one real root of eq, found by the bisection method.
// Every real root x satisfies |x| <= M = 1 + max(|b/a|, |c/a|, |d/a|),
// so f(-M) and f(M) have opposite signs.
static double find_real_root(CubicEquation eq) {
  double m = fabs(eq.b / eq.a);
  if (fabs(eq.c / eq.a) > m) {
    m = fabs(eq.c / eq.a);
  }
  if (fabs(eq.d / eq.a) > m) {
    m = fabs(eq.d / eq.a);
  }
  m = m + 1;

  double low = -m, high = m;
  double f_low = evaluate(eq, low);
  while (high - low > 1e-12) {
    double mid = (low + high) / 2;
    double f_mid = evaluate(eq, mid);
    if (f_mid == 0) {
      return mid;
    }
    if ((f_low < 0) == (f_mid < 0)) {   // same sign: the root is in [mid, high]
      low = mid;
      f_low = f_mid;
    } else {                            // the root is in [low, mid]
      high = mid;
    }
  }
  return (low + high) / 2;
}

// Divides a x^3 + b x^2 + c x + d by (x - r), where r is a root,
// and returns the quotient p x^2 + q x + s (synthetic division).
static QuadraticEquation deflate(CubicEquation eq, double r) {
  QuadraticEquation q;
  q.a = eq.a;
  q.b = eq.b + r * q.a;
  q.c = eq.c + r * q.b;
  return q;
}

CubicRealRoots cubic_real_roots(CubicEquation eq) {
  CubicRealRoots roots = {0, {0, 0, 0}};
  double r = find_real_root(eq);
  QuadraticRealRoots q = quadratic_real_roots(deflate(eq, r));
  double candidates[3];
  int n = 0;

  candidates[n++] = r;
  if (q.count >= 1) {
    candidates[n++] = q.x1;
  }
  if (q.count == 2) {
    candidates[n++] = q.x2;
  }

  // keep only different roots
  for (int i = 0; i < n; i++) {
    int is_new = 1;
    for (int j = 0; j < roots.count; j++) {
      if (fabs(candidates[i] - roots.x[j]) < EPS) {
        is_new = 0;
      }
    }
    if (is_new) {
      roots.x[roots.count++] = candidates[i];
    }
  }

  // sort in increasing order
  for (int i = 0; i < roots.count; i++) {
    for (int j = i + 1; j < roots.count; j++) {
      if (roots.x[j] < roots.x[i]) {
        double temp = roots.x[i];
        roots.x[i] = roots.x[j];
        roots.x[j] = temp;
      }
    }
  }
  return roots;
}

CubicComplexRoots cubic_complex_roots(CubicEquation eq) {
  CubicComplexRoots roots;
  double r = find_real_root(eq);
  QuadraticComplexRoots q = quadratic_complex_roots(deflate(eq, r));
  roots.x[0] = complex_make(r, 0);
  roots.x[1] = q.x1;
  roots.x[2] = q.x2;
  return roots;
}
