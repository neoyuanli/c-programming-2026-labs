#include "numerical.h"

#include <math.h>
#include <stddef.h>

#define SCAN_INTERVALS 1024u
#define MAX_INTERVALS (1u << 20)
#define DEFAULT_ARGMAX_BUDGET 4096u

static double effective_tolerance(double epsilon) {
  return epsilon < EPS ? EPS : epsilon;
}

static double simpson(double (*f)(double), double left, double right,
  size_t n) {
  const double h = (right - left) / (double)n;
  double sum = f(left) + f(right);

  for (size_t i = 1; i < n; ++i)
    sum += (i % 2u == 0u ? 2.0 : 4.0) * f(left + (double)i * h);

  return sum * h / 3.0;
}

double integrate(double (*f)(double), double left, double right,
  double epsilon) {
  if (!f || !(left < right) || !(epsilon > 0.0))
    return NAN;

  epsilon = effective_tolerance(epsilon);

  double previous = simpson(f, left, right, 2);

  for (size_t n = 4; n <= MAX_INTERVALS; n *= 2) {
    const double current = simpson(f, left, right, n);

    if (!isfinite(current))
      return NAN;

    if (fabs(current - previous) <= 15.0 * epsilon)
      return current + (current - previous) / 15.0;

    previous = current;
  }

  return previous;
}

static int opposite_signs(double a, double b) {
  return (a < 0.0 && b > 0.0) || (a > 0.0 && b < 0.0);
}

static double bisect(double (*f)(double), double left, double right,
  double f_left, double epsilon) {
  while (right - left > epsilon) {
    const double mid = left + (right - left) / 2.0;
    const double f_mid = f(mid);

    if (fabs(f_mid) <= EPS)
      return mid;

    if (opposite_signs(f_left, f_mid)) {
      right = mid;
    } else {
      left = mid;
      f_left = f_mid;
    }
  }

  return left + (right - left) / 2.0;
}

double find_root(double (*f)(double), double left, double right,
  double epsilon) {
  if (!f || !(left < right) || !(epsilon > 0.0))
    return NAN;

  epsilon = effective_tolerance(epsilon);

  double x0 = left;
  double f0 = f(x0);

  if (fabs(f0) <= EPS)
    return x0;

  const double width = right - left;

  for (size_t i = 1; i <= SCAN_INTERVALS; ++i) {
    const double x1 = (i == SCAN_INTERVALS)
      ? right
      : left + width * (double)i / (double)SCAN_INTERVALS;
    const double f1 = f(x1);

    if (fabs(f1) <= EPS)
      return x1;
    if (opposite_signs(f0, f1))
      return bisect(f, x0, x1, f0, epsilon);

    x0 = x1;
    f0 = f1;
  }

  return NAN;
}

double find_argmax(double (*f)(double), double left, double right) {
  return find_argmax_with_budget(f, left, right, DEFAULT_ARGMAX_BUDGET);
}

double find_argmax_with_budget(double (*f)(double), double left, double right,
  size_t max_evals) {
  /* TODO: Implement this function. */
  return NAN;
}
