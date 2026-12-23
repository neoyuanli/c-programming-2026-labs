#include "sort.h"

static void swap(int *x, int *y) {
  int t = *x;
  *x = *y;
  *y = t;
}

void bubble_sort(int *a, int n) {
  // After each pass, the largest remaining element is at a[end].
  for (int end = n - 1; end > 0; end--) {
    int swapped = 0;
    for (int i = 0; i < end; i++) {
      if (a[i] > a[i + 1]) {
        swap(&a[i], &a[i + 1]);
        swapped = 1;
      }
    }
    if (!swapped) {
      return;  // no swap in this pass: already sorted
    }
  }
}

void selection_sort(int *a, int n) {
  for (int i = 0; i < n - 1; i++) {
    int min = i;
    for (int j = i + 1; j < n; j++) {
      if (a[j] < a[min]) {
        min = j;
      }
    }
    swap(&a[i], &a[min]);
  }
}

// Sorts a[lo..hi].
static void quick_sort_range(int *a, int lo, int hi) {
  if (lo >= hi) {
    return;
  }
  int pivot = a[(lo + hi) / 2];
  int i = lo, j = hi;
  // Move elements < pivot to the left and elements > pivot to the right.
  // Elements equal to the pivot may end up on either side.
  while (i <= j) {
    while (a[i] < pivot) {
      i++;
    }
    while (a[j] > pivot) {
      j--;
    }
    if (i <= j) {
      swap(&a[i], &a[j]);
      i++;
      j--;
    }
  }
  // Now a[lo..j] <= pivot and a[i..hi] >= pivot.
  quick_sort_range(a, lo, j);
  quick_sort_range(a, i, hi);
}

void quick_sort(int *a, int n) {
  quick_sort_range(a, 0, n - 1);
}
