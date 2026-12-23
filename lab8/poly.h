#ifndef POLY_H
#define POLY_H

// Two doubles are considered equal if they differ by less than EPS.
#define EPS 1e-9

// Every function that can fail returns a status code.
typedef enum {
  POLY_OK = 0,             // success
  POLY_OUT_OF_MEMORY,      // malloc / calloc returned NULL
  POLY_INVALID_ARGUMENT,   // a pointer argument is NULL, or a degree is negative
  POLY_ZERO_POLYNOMIAL     // the operation makes no sense for the zero polynomial
} PolyStatus;

// The polynomial c[0] + c[1] x + c[2] x^2 + ... + c[degree] x^degree
// (the same struct as in the lectures).
// Rules that every function keeps:
//   - coefficients[i] is the coefficient of x^i, for i = 0 .. degree
//   - the leading coefficient is not 0, except for the zero polynomial,
//     which has degree 0 and coefficient 0
//   - after polynomial_init, coefficients is NULL and capacity is 0;
//     this also means the zero polynomial
typedef struct {
  int degree;              // uses coefficients[0..degree]
  int capacity;            // number of doubles allocated
  double *coefficients;    // coefficients[i] is the coefficient of x^i
} Polynomial;

// ---------- basic functions (already written in poly.c) ----------

// Every Polynomial must be initialized before use and freed after use.
void polynomial_init(Polynomial *poly);
void polynomial_free(Polynomial *poly);

// result = coefficients[0] + coefficients[1] x + ... + coefficients[degree] x^degree
// Errors: POLY_INVALID_ARGUMENT if a pointer is NULL or degree < 0.
PolyStatus polynomial_from_array(const double coefficients[], int degree,
                                 Polynomial *result);

// Returns the value of poly at x (Horner's rule).
double polynomial_evaluate(const Polynomial *poly, double x);

// Prints poly, for example 3x^3 - x + 5, followed by a newline.
void polynomial_print(const Polynomial *poly);

// Returns a short description of status, for example "ok".
const char *poly_status_message(PolyStatus status);

// ---------- arithmetic (already written in poly.c) ----------
// Inputs come first (const), the output comes last.
// The output may be the same object as an input, e.g. polynomial_add(&p, &q, &p).
// On error, the output is left unchanged.
// Every function returns POLY_INVALID_ARGUMENT if one of its pointers is NULL.

// result = a + b
PolyStatus polynomial_add(const Polynomial *a, const Polynomial *b,
                          Polynomial *result);

// result = a - b
PolyStatus polynomial_subtract(const Polynomial *a, const Polynomial *b,
                               Polynomial *result);

// result = a * b
PolyStatus polynomial_multiply(const Polynomial *a, const Polynomial *b,
                               Polynomial *result);

// result = poly'  (the derivative of a constant is 0)
// Example: (3x^3 - x + 5)' = 9x^2 - 1
PolyStatus polynomial_derivative(const Polynomial *poly, Polynomial *result);

// ---------- the function you write (in poly.c) ----------

// Finds all DIFFERENT real roots of poly, in increasing order.
// roots must have room for at least poly->degree doubles.
// *count is set to the number of roots found (it may be 0).
// A multiple root such as 1 in (x - 1)^2 is reported only once.
// poly itself is not changed.
// Errors: POLY_INVALID_ARGUMENT if poly, roots or count is NULL;
//         POLY_ZERO_POLYNOMIAL if poly is the zero polynomial
//         (every x is a root, so the roots cannot be listed).
PolyStatus polynomial_find_roots(const Polynomial *poly, double roots[], int *count);

#endif
