#ifndef SORT_H
#define SORT_H

// Each function sorts a[0], ..., a[n-1] in increasing order (in place).
// If n is 0 or 1, there is nothing to do.

// Bubble sort: in each pass, swap every pair of adjacent elements
// that are in the wrong order.
// If a pass makes no swap, stop early.
// (Then an already sorted array takes only O(n) time.)
void bubble_sort(int *a, int n);

// Selection sort: in pass i, find the smallest element of a[i..n-1]
// and swap it with a[i].
void selection_sort(int *a, int n);

// Quicksort: choose a pivot, split the array into a part <= pivot
// and a part >= pivot, then sort both parts recursively.
// Hint: write a helper function quick_sort_range(int *a, int lo, int hi).
void quick_sort(int *a, int n);

#endif
