#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "complex.h"

static int double_equals(double a, double b) {
  return fabs(a - b) < 1e-6;
}

// Returns 1 if z is equal to re + im * i
static int complex_equals(Complex z, double re, double im) {
  return double_equals(z.re, re) && double_equals(z.im, im);
}

void TestCase1() {
  // complex_make and complex_add: (1 + 2i) + (3 - 4i) = 4 - 2i
  Complex z = complex_make(1, 2);
  Complex w = complex_make(3, -4);
  assert(z.re == 1 && z.im == 2);
  assert(complex_equals(complex_add(z, w), 4, -2));
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // complex_sub: (1 + 2i) - (3 - 4i) = -2 + 6i
  Complex z = complex_make(1, 2);
  Complex w = complex_make(3, -4);
  assert(complex_equals(complex_sub(z, w), -2, 6));
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // complex_mul: (1 + 2i)(3 - 4i) = 11 + 2i,  i * i = -1
  Complex z = complex_make(1, 2);
  Complex w = complex_make(3, -4);
  Complex i = complex_make(0, 1);
  assert(complex_equals(complex_mul(z, w), 11, 2));
  assert(complex_equals(complex_mul(i, i), -1, 0));
  printf("Passed %s\n", __func__);
}

void TestCase4() {
  // complex_div: (11 + 2i) / (3 - 4i) = 1 + 2i,  dividing by 0 gives 0
  Complex z = complex_make(11, 2);
  Complex w = complex_make(3, -4);
  Complex zero = complex_make(0, 0);
  assert(complex_equals(complex_div(z, w), 1, 2));
  assert(complex_equals(complex_div(z, zero), 0, 0));
  printf("Passed %s\n", __func__);
}

void TestCase5() {
  // complex_abs and complex_arg
  const double PI = acos(-1.0);
  assert(double_equals(complex_abs(complex_make(3, 4)), 5));
  assert(double_equals(complex_arg(complex_make(1, 0)), 0));
  assert(double_equals(complex_arg(complex_make(0, 1)), PI / 2));
  assert(double_equals(complex_arg(complex_make(-1, 0)), PI));
  printf("Passed %s\n", __func__);
}

void TestCase6() {
  // complex_sqrt: sqrt(4) = 2,  sqrt(-4) = 2i,  sqrt(3 + 4i) = 2 + i
  assert(complex_equals(complex_sqrt(complex_make(4, 0)), 2, 0));
  assert(complex_equals(complex_sqrt(complex_make(-4, 0)), 0, 2));
  assert(complex_equals(complex_sqrt(complex_make(3, 4)), 2, 1));
  printf("Passed %s\n", __func__);
}

void TestCase7() {
  // complex_cbrt: cbrt(8) = 2,  cbrt(-8) = 1 + 1.732051i,  cbrt(i) = 0.866025 + 0.5i
  assert(complex_equals(complex_cbrt(complex_make(8, 0)), 2, 0));
  assert(complex_equals(complex_cbrt(complex_make(-8, 0)), 1, sqrt(3)));
  assert(complex_equals(complex_cbrt(complex_make(0, 1)), sqrt(3) / 2, 0.5));
  printf("Passed %s\n", __func__);
}

void TestCase8() {
  // complex_print: check the output with your eyes
  printf("Should print 1.000000+2.000000i : ");
  complex_print(complex_make(1, 2));
  printf("\n");
  printf("Should print 1.000000-2.000000i : ");
  complex_print(complex_make(1, -2));
  printf("\n");
  printf("Printed %s (check it yourself)\n", __func__);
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
