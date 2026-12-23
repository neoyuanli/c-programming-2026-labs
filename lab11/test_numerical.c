#include "numerical.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

#ifdef NDEBUG
#error "Do not compile the tests with NDEBUG defined."
#endif

static const double EPSILON = 1e-8;

static size_t eval_count;

static double (*counted_target)(double);

static void Near(double actual, double expected, double tolerance) {
  assert(fabs(actual - expected) <= tolerance);
}

static double Identity(double x) {
  return x;
}

static double Square(double x) {
  return x * x;
}

static double SquareMinusTwo(double x) {
  return Square(x) - 2.0;
}

static double InteriorPeak(double x) {
  return 3.0 - Square(x - 0.37);
}

static double UnequalPeaks(double x) {
  return fmax(1.0 - Square(x + 1.0), 2.0 - Square(x - 1.0));
}

static double EqualPeaks(double x) {
  return -Square(Square(x) - 1.0);
}

static double OscillatingPeaks(double x) {
  return 2.0 - Square(x - 0.37) * (1.0 + 0.9 * cos(30.0 * x));
}

static double NarrowHigherPeak(double x) {
  return fmax(1.0 - Square(x + 0.8), 1.2 - 500.0 * Square(x - 0.63));
}

static double ConstantOne(double x) {
  (void)x;
  return 1.0;
}

static double CosineMinusX(double x) {
  return cos(x) - x;
}

static double ExpNegXMinusTwoX(double x) {
  return exp(-x) - 2.0 * x;
}

static double LogXPlusX(double x) {
  return log(x) + x;
}

static double TwoRoots(double x) {
  return (x - 0.2) * (x - 0.8);
}

static double CountedEval(double x) {
  ++eval_count;
  return counted_target(x);
}

static void CheckArgmax(double (*f)(double), double left, double right,
                        double expected_value) {
  eval_count = 0;
  counted_target = f;
  const double x = find_argmax(CountedEval, left, right);
  assert(eval_count <= 4096u);
  assert(x >= left && x <= right);
  Near(f(x), expected_value, 1e-6);
}

static void TestIntegrateXSquared(void) {
  Near(integrate(Square, -1.0, 2.0, EPSILON), 3.0, EPSILON);
  puts("Passed TestIntegrateXSquared");
}

static void TestIntegrateSine(void) {
  Near(integrate(sin, 0.0, acos(-1.0), EPSILON), 2.0, EPSILON);
  puts("Passed TestIntegrateSine");
}

static void TestIntegrateExponential(void) {
  Near(integrate(exp, 0.0, 1.0, EPSILON), exp(1.0) - 1.0, EPSILON);
  puts("Passed TestIntegrateExponential");
}

static void TestIntegrateLinear(void) {
  Near(integrate(Identity, -1.0, 1.0, EPSILON), 0.0, EPSILON);
  puts("Passed TestIntegrateLinear");
}

static void TestIntegrateConstant(void) {
  Near(integrate(ConstantOne, 2.0, 5.0, EPSILON), 3.0, EPSILON);
  puts("Passed TestIntegrateConstant");
}

static void TestIntegrateEmptyInterval(void) {
  assert(isnan(integrate(Square, 1.0, 1.0, EPSILON)));
  puts("Passed TestIntegrateEmptyInterval");
}

static void TestFindRootSquareMinusTwo(void) {
  Near(find_root(SquareMinusTwo, 0.0, 2.0, EPSILON), sqrt(2.0), EPSILON);
  puts("Passed TestFindRootSquareMinusTwo");
}

static void TestFindRootCosineEqualsX(void) {
  Near(find_root(CosineMinusX, 0.0, 1.0, EPSILON), 0.739085133215, EPSILON);
  puts("Passed TestFindRootCosineEqualsX");
}

static void TestFindRootExponentialEqualsTwiceX(void) {
  Near(find_root(ExpNegXMinusTwoX, 0.0, 1.0, EPSILON),
    0.351733711249, EPSILON);
  puts("Passed TestFindRootExponentialEqualsTwiceX");
}

static void TestFindRootLogEqualsNegativeX(void) {
  Near(find_root(LogXPlusX, 0.1, 1.0, EPSILON), 0.567143290410, EPSILON);
  puts("Passed TestFindRootLogEqualsNegativeX");
}

static void TestFindRootAtRightEndpoint(void) {
  Near(find_root(Identity, -1.0, 0.0, EPSILON), 0.0, EPSILON);
  puts("Passed TestFindRootAtRightEndpoint");
}

static void TestFindRootWithSameSignAtEndpoints(void) {
  const double x = find_root(TwoRoots, 0.0, 1.0, EPSILON);
  assert(x >= 0.0 && x <= 1.0);
  Near(TwoRoots(x), 0.0, EPSILON);
  puts("Passed TestFindRootWithSameSignAtEndpoints");
}

static void TestFindRootWithoutRoot(void) {
  assert(isnan(find_root(ConstantOne, 0.0, 1.0, EPSILON)));
  puts("Passed TestFindRootWithoutRoot");
}

static void TestFindArgmaxAtRightEndpoint(void) {
  CheckArgmax(Identity, -2.0, -1.0, -1.0);
  puts("Passed TestFindArgmaxAtRightEndpoint");
}

static void TestFindArgmaxAtLeftEndpoint(void) {
  CheckArgmax(Square, -2.0, -1.0, 4.0);
  puts("Passed TestFindArgmaxAtLeftEndpoint");
}

static void TestFindArgmaxAtInteriorPeak(void) {
  CheckArgmax(InteriorPeak, -1.0, 2.0, 3.0);
  puts("Passed TestFindArgmaxAtInteriorPeak");
}

static void TestFindArgmaxWithUnequalPeaks(void) {
  CheckArgmax(UnequalPeaks, -2.0, 2.0, 2.0);
  puts("Passed TestFindArgmaxWithUnequalPeaks");
}

static void TestFindArgmaxWithEqualPeaks(void) {
  CheckArgmax(EqualPeaks, -2.0, 2.0, 0.0);
  puts("Passed TestFindArgmaxWithEqualPeaks");
}

static void TestFindArgmaxOfConstant(void) {
  CheckArgmax(ConstantOne, -2.0, 2.0, 1.0);
  puts("Passed TestFindArgmaxOfConstant");
}

static void TestFindArgmaxWithOscillatingPeaks(void) {
  CheckArgmax(OscillatingPeaks, -1.0, 2.0, 2.0);
  puts("Passed TestFindArgmaxWithOscillatingPeaks");
}

static void TestFindArgmaxWithNarrowHigherPeak(void) {
  CheckArgmax(NarrowHigherPeak, -2.0, 2.0, 1.2);
  puts("Passed TestFindArgmaxWithNarrowHigherPeak");
}

static void TestFindArgmaxDefaultBudget(void) {
  CheckArgmax(sin, 0.0, acos(-1.0), 1.0);
  puts("Passed TestFindArgmaxDefaultBudget");
}

static void TestFindArgmaxWithExplicitBudget(void) {
  eval_count = 0;
  counted_target = InteriorPeak;
  const double x = find_argmax_with_budget(CountedEval, -1.0, 2.0, 64);
  assert(eval_count <= 64);
  assert(x >= -1.0 && x <= 2.0);
  Near(InteriorPeak(x), 3.0, 1e-6);
  puts("Passed TestFindArgmaxWithExplicitBudget");
}

int main(void) {
  TestIntegrateXSquared();
  TestIntegrateSine();
  TestIntegrateExponential();
  TestIntegrateLinear();
  TestIntegrateConstant();
  TestIntegrateEmptyInterval();
  TestFindRootSquareMinusTwo();
  TestFindRootCosineEqualsX();
  TestFindRootExponentialEqualsTwiceX();
  TestFindRootLogEqualsNegativeX();
  TestFindRootAtRightEndpoint();
  TestFindRootWithSameSignAtEndpoints();
  TestFindRootWithoutRoot();
  TestFindArgmaxAtRightEndpoint();
  TestFindArgmaxAtLeftEndpoint();
  TestFindArgmaxAtInteriorPeak();
  TestFindArgmaxWithUnequalPeaks();
  TestFindArgmaxWithEqualPeaks();
  TestFindArgmaxOfConstant();
  TestFindArgmaxWithOscillatingPeaks();
  TestFindArgmaxWithNarrowHigherPeak();
  TestFindArgmaxDefaultBudget();
  TestFindArgmaxWithExplicitBudget();
  puts("All numerical tests passed.");
  return 0;
}
