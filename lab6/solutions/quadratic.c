#include <math.h>
#include "../quadratic.h"

// Read quadratic.h first: it describes what each function should do.
// You can use every function from complex.h (finish complex.c first).

QuadraticRealRoots quadratic_real_roots(QuadraticEquation eq) {
  QuadraticRealRoots roots = {0, 0, 0};
  double d = eq.b * eq.b - 4 * eq.a * eq.c;
  if (fabs(d) < EPS) {
    roots.count = 1;
    roots.x1 = roots.x2 = -eq.b / (2 * eq.a);
  } else if (d > 0) {
    double r1 = (-eq.b - sqrt(d)) / (2 * eq.a);
    double r2 = (-eq.b + sqrt(d)) / (2 * eq.a);
    roots.count = 2;
    roots.x1 = (r1 < r2) ? r1 : r2;
    roots.x2 = (r1 < r2) ? r2 : r1;
  }
  return roots;
}

QuadraticComplexRoots quadratic_complex_roots(QuadraticEquation eq) {
  QuadraticComplexRoots roots;
  Complex minus_b = complex_make(-eq.b, 0);
  Complex two_a = complex_make(2 * eq.a, 0);
  Complex sqrt_d = complex_sqrt(complex_make(eq.b * eq.b - 4 * eq.a * eq.c, 0));
  roots.x1 = complex_div(complex_add(minus_b, sqrt_d), two_a);
  roots.x2 = complex_div(complex_sub(minus_b, sqrt_d), two_a);
  return roots;
}
