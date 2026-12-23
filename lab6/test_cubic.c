#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "cubic.h"

static int double_equals(double a, double b) {
  return fabs(a - b) < 1e-6;
}

// Returns how many of the three roots are equal to re + im * i.
// (The complex roots may be stored in any order, so we just count.)
static int count_root(CubicComplexRoots roots, double re, double im) {
  int count = 0;
  for (int i = 0; i < 3; i++) {
    if (double_equals(roots.x[i].re, re) && double_equals(roots.x[i].im, im)) {
      count++;
    }
  }
  return count;
}

void TestCase1() {
  // x^3 - 6x^2 + 11x - 6 = 0: real roots 1, 2, 3
  CubicEquation eq = {1, -6, 11, -6};
  CubicRealRoots roots = cubic_real_roots(eq);
  assert(roots.count == 3);
  assert(double_equals(roots.x[0], 1));
  assert(double_equals(roots.x[1], 2));
  assert(double_equals(roots.x[2], 3));
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // x^3 - 3x + 2 = (x - 1)^2 (x + 2) = 0: real roots -2, 1 (1 is a double root)
  CubicEquation eq = {1, 0, -3, 2};
  CubicRealRoots roots = cubic_real_roots(eq);
  assert(roots.count == 2);
  assert(double_equals(roots.x[0], -2));
  assert(double_equals(roots.x[1], 1));
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // x^3 - 1 = 0: only one real root, 1
  // x^3 = 0: only one real root, 0 (a triple root)
  CubicEquation eq1 = {1, 0, 0, -1};
  CubicEquation eq2 = {1, 0, 0, 0};
  CubicRealRoots roots1 = cubic_real_roots(eq1);
  CubicRealRoots roots2 = cubic_real_roots(eq2);
  assert(roots1.count == 1);
  assert(double_equals(roots1.x[0], 1));
  assert(roots2.count == 1);
  assert(double_equals(roots2.x[0], 0));
  printf("Passed %s\n", __func__);
}

void TestCase4() {
  // x^3 - 6x^2 + 11x - 6 = 0: complex roots 1, 2, 3
  CubicEquation eq = {1, -6, 11, -6};
  CubicComplexRoots roots = cubic_complex_roots(eq);
  assert(count_root(roots, 1, 0) == 1);
  assert(count_root(roots, 2, 0) == 1);
  assert(count_root(roots, 3, 0) == 1);
  printf("Passed %s\n", __func__);
}

void TestCase5() {
  // x^3 - 3x + 2 = 0: complex roots 1, 1, -2
  CubicEquation eq = {1, 0, -3, 2};
  CubicComplexRoots roots = cubic_complex_roots(eq);
  assert(count_root(roots, 1, 0) == 2);
  assert(count_root(roots, -2, 0) == 1);
  printf("Passed %s\n", __func__);
}

void TestCase6() {
  // x^3 - 1 = 0: complex roots 1, -1/2 + (sqrt(3)/2)i, -1/2 - (sqrt(3)/2)i
  CubicEquation eq = {1, 0, 0, -1};
  CubicComplexRoots roots = cubic_complex_roots(eq);
  assert(count_root(roots, 1, 0) == 1);
  assert(count_root(roots, -0.5, sqrt(3) / 2) == 1);
  assert(count_root(roots, -0.5, -sqrt(3) / 2) == 1);
  printf("Passed %s\n", __func__);
}

void TestCase7() {
  // x^3 = 0: complex roots 0, 0, 0
  CubicEquation eq = {1, 0, 0, 0};
  CubicComplexRoots roots = cubic_complex_roots(eq);
  assert(count_root(roots, 0, 0) == 3);
  printf("Passed %s\n", __func__);
}

int main() {
  TestCase1();
  TestCase2();
  TestCase3();
  TestCase4();
  TestCase5();
  TestCase6();
  TestCase7();
  printf("\nAll tests passed!\n");
  return 0;
}
