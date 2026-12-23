#ifndef COMPLEX_H
#define COMPLEX_H

// Two doubles are considered equal if they differ by less than EPS.
#define EPS 1e-9

// A complex number re + im * i
typedef struct {
  double re;  // real part
  double im;  // imaginary part
} Complex;

// Returns the complex number re + im * i
Complex complex_make(double re, double im);

// Returns z + w
Complex complex_add(Complex z, Complex w);

// Returns z - w
Complex complex_sub(Complex z, Complex w);

// Returns z * w
// (a + bi)(c + di) = (ac - bd) + (ad + bc)i
Complex complex_mul(Complex z, Complex w);

// Returns z / w
// Hint: multiply the numerator and the denominator by the conjugate of w.
// If w is 0 (both parts are 0), return 0 (that is, 0 + 0i).
Complex complex_div(Complex z, Complex w);

// Returns the modulus |z| = sqrt(re^2 + im^2)
double complex_abs(Complex z);

// Returns the argument of z, an angle in (-pi, pi].
// Hint: use atan2(z.im, z.re) from <math.h>.
double complex_arg(Complex z);

// Returns the principal square root of z.
// Use the polar form: the modulus is sqrt(|z|), the argument is arg(z) / 2.
// Example: complex_sqrt(-4) = 2i
Complex complex_sqrt(Complex z);

// Returns the principal cube root of z.
// Use the polar form: the modulus is cbrt(|z|), the argument is arg(z) / 3.
// Example: complex_cbrt(8) = 2, complex_cbrt(-8) = 1 + 1.732051i (not -2!)
Complex complex_cbrt(Complex z);

// Prints z in the form 1.000000+2.000000i or 1.000000-2.000000i
// (no newline at the end).
void complex_print(Complex z);

#endif
