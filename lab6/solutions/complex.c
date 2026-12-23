#include <stdio.h>
#include <math.h>
#include "../complex.h"

// Read complex.h first: it describes what each function should do.

Complex complex_make(double re, double im) {
  Complex z;
  z.re = re;
  z.im = im;
  return z;
}

Complex complex_add(Complex z, Complex w) {
  return complex_make(z.re + w.re, z.im + w.im);
}

Complex complex_sub(Complex z, Complex w) {
  return complex_make(z.re - w.re, z.im - w.im);
}

Complex complex_mul(Complex z, Complex w) {
  return complex_make(z.re * w.re - z.im * w.im,
                      z.re * w.im + z.im * w.re);
}

Complex complex_div(Complex z, Complex w) {
  double denominator = w.re * w.re + w.im * w.im;
  if (denominator == 0) {
    return complex_make(0, 0);
  }
  return complex_make((z.re * w.re + z.im * w.im) / denominator,
                      (z.im * w.re - z.re * w.im) / denominator);
}

double complex_abs(Complex z) {
  return sqrt(z.re * z.re + z.im * z.im);
}

double complex_arg(Complex z) {
  return atan2(z.im, z.re);
}

Complex complex_sqrt(Complex z) {
  double r = sqrt(complex_abs(z));
  double theta = complex_arg(z) / 2;
  return complex_make(r * cos(theta), r * sin(theta));
}

Complex complex_cbrt(Complex z) {
  double r = cbrt(complex_abs(z));
  double theta = complex_arg(z) / 3;
  return complex_make(r * cos(theta), r * sin(theta));
}

void complex_print(Complex z) {
  printf("%f%+fi", z.re, z.im);
}
