#include "numerical.h"

#include <math.h>

double find_argmax_with_budget(double (*f)(double), double left, double right,
  size_t max_evals) {
  if (!f || !isfinite(left) || !isfinite(right) || left > right || max_evals < 2)
    return NAN;
  if (left == right)
    return left;

  double best = left;
  double best_value = f(left);
  double value = f(right);
  size_t used = 2;
  if (value > best_value) {
    best = right;
    best_value = value;
  }

  /* Sample complete grids, evaluating only the new midpoints each round. */
  const size_t sample_limit = max_evals - max_evals / 4;
  size_t intervals = 1;
  while (intervals <= sample_limit - used && intervals <= sample_limit / 2) {
    intervals *= 2;
    for (size_t i = 1; i < intervals; i += 2) {
      const double t = (double)i / (double)intervals;
      const double x = (1.0 - t) * left + t * right;
      value = f(x);
      ++used;
      if (value > best_value) {
        best = x;
        best_value = value;
      }
    }
  }

  /* Refine the best point, halving the step when neither side improves. */
  const double scale = 1.0 / (double)(intervals > 1 ? intervals : 2);
  double step = right * scale - left * scale;
  while (used < max_evals) {
    const double a = fmax(left, best - step);
    const double b = fmin(right, best + step);
    if (a == best && b == best)
      break;

    double fa = best_value;
    double fb = best_value;
    if (a != best) {
      fa = f(a);
      ++used;
    }
    if (b != best && used < max_evals) {
      fb = f(b);
      ++used;
    }

    if (fa > best_value && fa >= fb) {
      best = a;
      best_value = fa;
    } else if (fb > best_value) {
      best = b;
      best_value = fb;
    } else {
      step *= 0.5;
    }
  }
  return best;
}
