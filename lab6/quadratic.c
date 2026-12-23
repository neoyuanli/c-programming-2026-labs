#include <math.h>
#include "quadratic.h"

// Read quadratic.h first: it describes what each function should do.
// You can use every function from complex.h (finish complex.c first).

QuadraticRealRoots quadratic_real_roots(QuadraticEquation eq) {
  // TODO: implement this function
  QuadraticRealRoots roots = {0, 0, 0};
  return roots;
}

QuadraticComplexRoots quadratic_complex_roots(QuadraticEquation eq) {
  // TODO: implement this function
  QuadraticComplexRoots roots;
  roots.x1 = complex_make(0, 0);
  roots.x2 = complex_make(0, 0);
  return roots;
}
