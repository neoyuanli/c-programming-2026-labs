#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "sort.h"

// ---------------------------------------------------------------------------
// Helper functions (you do not need to change them)
// ---------------------------------------------------------------------------

#define NUM_SORTS 3

static const char *sort_names[NUM_SORTS] = {"bubble", "selection", "quick"};

// Runs sort number which (0 = bubble, 1 = selection, 2 = quick) on a.
static void run_sort(int which, int *a, int n) {
  if (which == 0) {
    bubble_sort(a, n);
  } else if (which == 1) {
    selection_sort(a, n);
  } else {
    quick_sort(a, n);
  }
}

// Returns 1 if a[0..n-1] is in increasing order, 0 otherwise.
static int is_sorted(const int *a, int n) {
  for (int i = 0; i + 1 < n; i++) {
    if (a[i] > a[i + 1]) {
      return 0;
    }
  }
  return 1;
}

// Returns 1 if a[0..n-1] and b[0..n-1] are equal, 0 otherwise.
static int array_equals(const int *a, const int *b, int n) {
  for (int i = 0; i < n; i++) {
    if (a[i] != b[i]) {
      return 0;
    }
  }
  return 1;
}

// Allocates an array of n ints (stops the program if malloc fails).
static int *new_array(int n) {
  int *a = malloc(sizeof(int) * (n > 0 ? n : 1));
  assert(a != NULL);
  return a;
}

// Fills a[0..n-1] with random numbers in [0, max_value].
// RAND_MAX may be only 32767, so two calls to rand() are combined.
static void fill_random(int *a, int n, int max_value, unsigned seed) {
  srand(seed);
  for (int i = 0; i < n; i++) {
    unsigned r = ((unsigned)rand() << 15) ^ (unsigned)rand();
    a[i] = (int)(r % ((unsigned)max_value + 1));
  }
}

// Fills a with 0, 1, ..., n-1.
static void fill_sorted(int *a, int n) {
  for (int i = 0; i < n; i++) {
    a[i] = i;
  }
}

// Fills a with n-1, ..., 1, 0.
static void fill_reversed(int *a, int n) {
  for (int i = 0; i < n; i++) {
    a[i] = n - 1 - i;
  }
}

// Sorts a copy of input with every sort and checks the result
// against expected.
static void check_all_sorts(const int *input, const int *expected, int n) {
  int *a = new_array(n);
  for (int which = 0; which < NUM_SORTS; which++) {
    if (n > 0) {
      memcpy(a, input, sizeof(int) * n);
    }
    run_sort(which, a, n);
    if (!array_equals(a, expected, n)) {
      printf("Wrong answer from %s sort\n", sort_names[which]);
    }
    assert(array_equals(a, expected, n));
  }
  free(a);
}

static int compare_ints(const void *x, const void *y) {
  int a = *(const int *)x;
  int b = *(const int *)y;
  return (a > b) - (a < b);
}

// Sorts a copy of input with sort number which, checks that the result
// is sorted, and returns the running time in seconds.
static double time_sort(int which, const int *input, int n) {
  int *a = new_array(n);
  memcpy(a, input, sizeof(int) * n);
  clock_t start = clock();
  run_sort(which, a, n);
  clock_t end = clock();
  assert(is_sorted(a, n));
  free(a);
  return (double)(end - start) / CLOCKS_PER_SEC;
}

// ---------------------------------------------------------------------------
// Correctness tests
// ---------------------------------------------------------------------------

void TestCase1() {
  // A small array
  int input[] = {5, 2, 9, 1, 7};
  int expected[] = {1, 2, 5, 7, 9};
  check_all_sorts(input, expected, 5);
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // n = 0: nothing to do (the program should not crash)
  int input0[] = {42};
  int expected0[] = {42};
  check_all_sorts(input0, expected0, 0);

  // n = 1
  int input1[] = {42};
  int expected1[] = {42};
  check_all_sorts(input1, expected1, 1);

  // n = 2
  int input2[] = {8, 3};
  int expected2[] = {3, 8};
  check_all_sorts(input2, expected2, 2);
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // All elements are equal
  int input1[] = {3, 3, 3, 3, 3, 3};
  int expected1[] = {3, 3, 3, 3, 3, 3};
  check_all_sorts(input1, expected1, 6);

  // Negative numbers and repeated numbers
  int input2[] = {0, -5, 3, -5, 2, -1, 3};
  int expected2[] = {-5, -5, -1, 0, 2, 3, 3};
  check_all_sorts(input2, expected2, 7);
  printf("Passed %s\n", __func__);
}

void TestCase4() {
  // Already sorted input and reversed input
  int sorted[10], reversed[10];
  fill_sorted(sorted, 10);
  fill_reversed(reversed, 10);
  check_all_sorts(sorted, sorted, 10);
  check_all_sorts(reversed, sorted, 10);
  printf("Passed %s\n", __func__);
}

void TestCase5() {
  // 1000 random numbers; the answer is computed with qsort from <stdlib.h>.
  // The second array has many repeated numbers (only 0..9).
  int n = 1000;
  int *input = new_array(n);
  int *expected = new_array(n);

  fill_random(input, n, 1000000, 1);
  memcpy(expected, input, sizeof(int) * n);
  qsort(expected, n, sizeof(int), compare_ints);
  check_all_sorts(input, expected, n);

  fill_random(input, n, 9, 2);
  memcpy(expected, input, sizeof(int) * n);
  qsort(expected, n, sizeof(int), compare_ints);
  check_all_sorts(input, expected, n);

  free(input);
  free(expected);
  printf("Passed %s\n", __func__);
}

// ---------------------------------------------------------------------------
// Running times
// ---------------------------------------------------------------------------

// Bubble sort and selection sort are O(n^2): they are only run up to this n.
#define MAX_SLOW_N 30000

// Running times on random input of different sizes.
void TimingBySize() {
  int sizes[] = {1000, 10000, 30000, 100000, 1000000, 10000000};
  int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

  printf("\nRunning time (seconds) on random input:\n");
  printf("%10s %10s %10s %10s\n", "n", "bubble", "selection", "quick");
  for (int k = 0; k < num_sizes; k++) {
    int n = sizes[k];
    int *input = new_array(n);
    fill_random(input, n, 1000000000, 100 + k);
    printf("%10d", n);
    for (int which = 0; which < NUM_SORTS; which++) {
      if (which < 2 && n > MAX_SLOW_N) {
        printf(" %10s", "-");  // too slow, skipped
      } else {
        printf(" %10.3f", time_sort(which, input, n));
      }
      fflush(stdout);  // show each number as soon as it is ready
    }
    printf("\n");
    free(input);
  }
}

// Running times on random, sorted and reversed input of the same size.
void TimingByInput() {
  int n = MAX_SLOW_N;
  int *input = new_array(n);

  printf("\nRunning time (seconds) for n = %d:\n", n);
  printf("%10s %10s %10s %10s\n", "input", "bubble", "selection", "quick");
  for (int kind = 0; kind < 3; kind++) {
    if (kind == 0) {
      fill_random(input, n, 1000000000, 7);
      printf("%10s", "random");
    } else if (kind == 1) {
      fill_sorted(input, n);
      printf("%10s", "sorted");
    } else {
      fill_reversed(input, n);
      printf("%10s", "reversed");
    }
    for (int which = 0; which < NUM_SORTS; which++) {
      printf(" %10.3f", time_sort(which, input, n));
      fflush(stdout);
    }
    printf("\n");
  }
  free(input);
}

int main() {
  TestCase1();
  TestCase2();
  TestCase3();
  TestCase4();
  TestCase5();
  printf("\nAll tests passed!\n");

  TimingBySize();
  TimingByInput();
  return 0;
}
