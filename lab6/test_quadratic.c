#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "quadratic.h"

static int double_equals(double a, double b) {
  return fabs(a - b) < 1e-6;
}

// Returns 1 if z is equal to re + im * i
static int complex_equals(Complex z, double re, double im) {
  return double_equals(z.re, re) && double_equals(z.im, im);
}

void TestCase1() {
  // x^2 - 3x + 2 = 0 has two real roots: 1 and 2
  QuadraticEquation eq = {1, -3, 2};
  QuadraticRealRoots roots = quadratic_real_roots(eq);
  assert(roots.count == 2);
  assert(double_equals(roots.x1, 1));
  assert(double_equals(roots.x2, 2));
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // x^2 - 2x + 1 = 0 has one (double) real root: 1
  QuadraticEquation eq = {1, -2, 1};
  QuadraticRealRoots roots = quadratic_real_roots(eq);
  assert(roots.count == 1);
  assert(double_equals(roots.x1, 1));
  assert(double_equals(roots.x2, 1));
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // x^2 + 1 = 0 has no real roots
  QuadraticEquation eq = {1, 0, 1};
  QuadraticRealRoots roots = quadratic_real_roots(eq);
  assert(roots.count == 0);
  printf("Passed %s\n", __func__);
}

void TestCase4() {
  // 2x^2 + 4x - 6 = 0 has roots -3 and 1 (x1 must be the smaller one)
  // -x^2 + 5x - 6 = 0 has roots 2 and 3 (a is negative here)
  QuadraticEquation eq1 = {2, 4, -6};
  QuadraticEquation eq2 = {-1, 5, -6};
  QuadraticRealRoots roots1 = quadratic_real_roots(eq1);
  QuadraticRealRoots roots2 = quadratic_real_roots(eq2);
  assert(roots1.count == 2);
  assert(double_equals(roots1.x1, -3));
  assert(double_equals(roots1.x2, 1));
  assert(roots2.count == 2);
  assert(double_equals(roots2.x1, 2));
  assert(double_equals(roots2.x2, 3));
  printf("Passed %s\n", __func__);
}

void TestCase5() {
  // x^2 - 3x + 2 = 0: x1 = (3 + 1) / 2 = 2, x2 = (3 - 1) / 2 = 1
  QuadraticEquation eq = {1, -3, 2};
  QuadraticComplexRoots roots = quadratic_complex_roots(eq);
  assert(complex_equals(roots.x1, 2, 0));
  assert(complex_equals(roots.x2, 1, 0));
  printf("Passed %s\n", __func__);
}

void TestCase6() {
  // x^2 + 1 = 0: x1 = i, x2 = -i
  QuadraticEquation eq = {1, 0, 1};
  QuadraticComplexRoots roots = quadratic_complex_roots(eq);
  assert(complex_equals(roots.x1, 0, 1));
  assert(complex_equals(roots.x2, 0, -1));
  printf("Passed %s\n", __func__);
}

void TestCase7() {
  // x^2 + 2x + 5 = 0: x1 = -1 + 2i, x2 = -1 - 2i
  QuadraticEquation eq = {1, 2, 5};
  QuadraticComplexRoots roots = quadratic_complex_roots(eq);
  assert(complex_equals(roots.x1, -1, 2));
  assert(complex_equals(roots.x2, -1, -2));
  printf("Passed %s\n", __func__);
}

void TestCase8() {
  // x^2 - 2x + 1 = 0: the double root 1 appears twice
  QuadraticEquation eq = {1, -2, 1};
  QuadraticComplexRoots roots = quadratic_complex_roots(eq);
  assert(complex_equals(roots.x1, 1, 0));
  assert(complex_equals(roots.x2, 1, 0));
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
  TestCase8();
  printf("\nAll tests passed!\n");
  return 0;
}
