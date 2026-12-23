#include <stdio.h>
#include <assert.h>

// Compute and return the least common multiple (LCM) of
// three integers: a, b, and c.
// remeber to transform negative numbers to positive ones.
// when one of the numbers is 0, return 0.
int lcm(int a, int b, int c) {
    if (a == 0 || b == 0 || c == 0) {
        return 0;              // Return 0 directly if any number is 0.
    }
    if (a < 0) a = -a;        // Convert negative numbers to positive.
    if (b < 0) b = -b;
    if (c < 0) c = -c;

    int result = a, x, y, t;
    // Compute lcm(lcm(a, b), c) using repeated division to find the gcd.
    x = result; y = b;
    while (y != 0) { t = x % y; x = y; y = t; }
    result = result / x * b;

    x = result; y = c;
    while (y != 0) { t = x % y; x = y; y = t; }
    result = result / x * c;
    return result;
}


void TestLcmCase1(int (*lcm)(int, int, int)) {
  int a = 4, b = 5, c = 6;
  int result = lcm(a, b, c);
  assert(result == 60);
  printf("Passed %s\n", __func__);
}

void TestLcmCase2(int (*lcm)(int, int, int)) {
  int a = 2, b = 2, c = 2;
  int result = lcm(a, b, c);
  assert(result == 2);
  printf("Passed %s\n", __func__);
}

void TestLcmCase3(int (*lcm)(int, int, int)) {
  int a = 0, b = 5, c = 10;
  int result = lcm(a, b, c);
  assert(result == 0);
  printf("Passed %s\n", __func__);
}

void TestLcmCase4(int (*lcm)(int, int, int)) {
  int a = -4, b = 5, c = 6;
  int result = lcm(a, b, c);
  assert(result == 60);
  printf("Passed %s\n", __func__);
}

void TestLcmCase5(int (*lcm)(int, int, int)) {
  int a = 7, b = 2, c = 14;
  int result = lcm(a, b, c);
  assert(result == 14);
  printf("Passed %s\n", __func__);
}

int main() {
  TestLcmCase1(lcm);
  TestLcmCase2(lcm);
  TestLcmCase3(lcm);
  TestLcmCase4(lcm);
  TestLcmCase5(lcm);
  printf("\nAll tests passed!\n");
  return 0;
}
