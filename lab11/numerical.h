#ifndef NUMERICAL_H
#define NUMERICAL_H

#include <stddef.h>

/*
 * Smallest absolute tolerance accepted by the numerical routines.
 * Tolerances below this value are clamped to EPS.
 */
#define EPS 1e-12

/*
 * Integrate f over [left, right] with an absolute error target of epsilon.
 * Returns NAN when f is NULL, the interval is empty, or epsilon is not
 * positive.
 */
double integrate(double (*f)(double), double left, double right,
  double epsilon);

/*
 * Find a sign-changing root of f in [left, right]. The interval is scanned,
 * so the endpoints do not need to bracket the root. Returns NAN when no root
 * is found or the arguments are invalid.
 */
double find_root(double (*f)(double), double left, double right,
  double epsilon);

/*
 * Approximate a maximizer of f on [left, right] using up to 4096 calls to f.
 */
double find_argmax(double (*f)(double), double left, double right);

/*
 * Return the best point found on [left, right] after at most max_evals calls
 * to f. Ties may be resolved by returning any of the best points found.
 * Returns NAN if f is NULL, the bounds are non-finite or reversed, or
 * max_evals is less than 2.
 */
double find_argmax_with_budget(double (*f)(double), double left, double right,
  size_t max_evals);

#endif
