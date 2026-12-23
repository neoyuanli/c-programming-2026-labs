#include <stdio.h>
#include <assert.h>

/*
 * Lab: the first non-prime >= m that satisfies Fermat's little theorem
 *
 * Background
 *   Fermat's little theorem: if p is prime, then 2^(p-1) mod p = 1.
 *   The converse is not always true: some composite numbers n also satisfy
 *   2^(n-1) mod n = 1. Such an n is called a "base-2 pseudoprime".
 *   The smallest one is 341 = 11 * 31.
 *
 * Task
 *   Implement the three functions below, in order.
 *   A later function may call the earlier ones.
 *   Use return statements: as soon as you know the answer, return it.
 *
 * Hint
 *   Do NOT compute 2^(n-1) first and then take the remainder:
 *   for n = 341, 2^340 is far too large for an int.
 *   Instead, take the remainder at every step: start with r = 1,
 *   then repeat r = r * 2 % n exactly e times.
 *   Since r is always less than n, r * 2 never overflows.
 */

// Return 1 if p is prime, and 0 otherwise.
// p can be any int value (including 0, 1 and negative numbers).
// Examples: is_prime(2) == 1, is_prime(9) == 0, is_prime(-7) == 0
int is_prime(int p) {
  if (p < 2)
    return 0;
  for (int d = 2; d * d <= p; d++) {
    if (p % d == 0)
      return 0;
  }
  return 1;
}

// Return the value of 2^e mod n.
// Assume e >= 0 and n >= 2.
// Example: pow2_mod(3, 5) == 3, because 2^3 = 8 and 8 mod 5 = 3
int pow2_mod(int e, int n) {
  int r = 1 % n;
  for (int i = 0; i < e; i++) {
    r = r * 2 % n;
  }
  return r;
}

// Return the first integer n that satisfies all three conditions:
//   (1) n >= m and n > 2;
//   (2) n is not prime;
//   (3) 2^(n-1) mod n == 1.
// Assume 1 <= m <= 10000.
// Example: first_pseudoprime_above(1) == 341
int first_pseudoprime_above(int m) {
  int n = m;
  if (n <= 2)
    n = 3;
  for (; ; n++) {
    if (!is_prime(n) && pow2_mod(n - 1, n) == 1)
      return n;
  }
}

void TestCase1() {
  // test is_prime
  assert(is_prime(-7) == 0);   // negative numbers are not prime
  assert(is_prime(0) == 0);
  assert(is_prime(1) == 0);    // 1 is not prime
  assert(is_prime(2) == 1);    // 2 is the smallest prime
  assert(is_prime(3) == 1);
  assert(is_prime(4) == 0);
  assert(is_prime(9) == 0);    // 9 = 3 * 3
  assert(is_prime(97) == 1);
  assert(is_prime(341) == 0);  // 341 = 11 * 31
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // test pow2_mod
  assert(pow2_mod(0, 5) == 1);      // 2^0 = 1
  assert(pow2_mod(3, 5) == 3);      // 2^3 = 8,     8 mod 5 = 3
  assert(pow2_mod(4, 7) == 2);      // 2^4 = 16,    16 mod 7 = 2
  assert(pow2_mod(10, 1000) == 24); // 2^10 = 1024, 1024 mod 1000 = 24
  assert(pow2_mod(6, 7) == 1);      // 7 is prime, so Fermat's theorem holds
  assert(pow2_mod(8, 9) == 4);      // 9 is composite, 2^8 mod 9 = 4, not 1
  assert(pow2_mod(340, 341) == 1);  // 341 is composite, yet 2^340 mod 341 = 1
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // test first_pseudoprime_above
  assert(first_pseudoprime_above(1) == 341);     // the smallest pseudoprime
  assert(first_pseudoprime_above(341) == 341);   // m itself satisfies the conditions
  assert(first_pseudoprime_above(342) == 561);   // 561 = 3 * 11 * 17
  assert(first_pseudoprime_above(1000) == 1105); // 1105 = 5 * 13 * 17
  assert(first_pseudoprime_above(2000) == 2047); // 2047 = 23 * 89
  printf("Passed %s\n", __func__);
}

int main() {
  TestCase1();
  TestCase2();
  TestCase3();
  printf("\nAll tests passed!\n");
  return 0;
}