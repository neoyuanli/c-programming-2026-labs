#include <math.h>
#include "cubic.h"

// Read cubic.h first: it describes what each function should do.
// You can use every function from quadratic.h and complex.h
// (finish quadratic.c and complex.c first).
// You may also write your own helper functions in this file.

CubicRealRoots cubic_real_roots(CubicEquation eq) {
  // TODO: implement this function
  CubicRealRoots roots = {0, {0, 0, 0}};
  return roots;
}

CubicComplexRoots cubic_complex_roots(CubicEquation eq) {
  // TODO: implement this function
  CubicComplexRoots roots;
  for (int i = 0; i < 3; i++) {
    roots.x[i] = complex_make(0, 0);
  }
  return roots;
}
