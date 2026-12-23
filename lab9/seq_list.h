#ifndef SEQ_LIST_H
#define SEQ_LIST_H

#include <stdio.h>

// ---------------------------------------------------------------------------
// Sequential list: a linear list stored in a dynamically allocated array.
//
// In class, a list was a plain array plus a separate length variable, and
// the caller had to make sure the array was big enough. Here the array, its
// length and its capacity are packed into one struct, and the list grows by
// itself when it runs out of space.
//
// Every operation returns a ListStatus telling the caller whether it worked.
// Results (an element, an index) are passed back through pointer parameters.
// ---------------------------------------------------------------------------

// Status codes returned by the list operations.
typedef enum {
  LIST_OK = 0,              // success
  LIST_ERR_NULL_PTR,        // a required pointer argument is NULL
  LIST_ERR_INVALID_ARG,     // an argument has an invalid value (e.g. capacity <= 0)
  LIST_ERR_NO_MEMORY,       // malloc/realloc failed
  LIST_ERR_INDEX,           // index out of range
  LIST_ERR_NOT_FOUND        // the key is not in the list
} ListStatus;

// A sequential list of integers.
// Invariant: 0 <= length <= capacity, and data points to an array that can
// hold `capacity` integers. Elements data[0] .. data[length-1] are valid.
typedef struct {
  int *data;       // the elements, allocated with malloc/realloc
  int length;      // number of elements currently in the list
  int capacity;    // number of elements data can hold
} SeqList;

// If an operation fails, the list must be left exactly as it was.

// Return a short English description of `status`, e.g. "index out of range".
// For a value that is not a ListStatus, return "unknown status".
// (Already implemented in seq_list.c.)
const char *list_status_str(ListStatus status);

// Initialize `list` as an empty list that can hold `capacity` elements:
// allocate the array, set length to 0 and capacity to `capacity`.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_INVALID_ARG (capacity <= 0),
//         LIST_ERR_NO_MEMORY.
ListStatus list_init(SeqList *list, int capacity);

// Free the array of `list` and reset it to data = NULL, length = 0,
// capacity = 0. Destroying a NULL pointer or an already destroyed list
// does nothing.
void list_destroy(SeqList *list);

// Store the element at index `idx` (0 <= idx < length) into *val.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_INDEX.
ListStatus list_get(const SeqList *list, int idx, int *val);

// Replace the element at index `idx` (0 <= idx < length) with `val`.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_INDEX.
ListStatus list_set(SeqList *list, int idx, int val);

// Print all elements to the stream `out` (use stdout for the screen).
// Numbers are separated by single spaces and followed by a newline,
// e.g. "10 20 30\n". A trailing space before the newline is allowed.
// An empty list prints just "\n".
// Errors: LIST_ERR_NULL_PTR.
ListStatus list_fprint(FILE *out, const SeqList *list);

// Make the capacity of `list` exactly `new_capacity`, keeping all elements,
// e.g. grow a list of capacity 1000 to capacity 2000.
// If the block after the array is free, the array can simply be extended in
// place; otherwise a new block of new_capacity elements is allocated, the
// elements are copied into it, and the old block is freed. realloc does
// exactly this, so you may use it, or write it with malloc + copy + free.
// Note: realloc returns NULL on failure and leaves the old block untouched,
// so do not assign its result straight back to list->data.
// If new_capacity <= capacity, nothing is changed and LIST_OK is returned.
// A destroyed list (data == NULL, capacity == 0) can be grown too.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_NO_MEMORY.
ListStatus list_reserve(SeqList *list, int new_capacity);

// Growth rule for append, insert and concat:
// when the list does not have enough room, the capacity is doubled
// (capacity * 2, then * 2 again, ... ) until the new elements fit, and then
// list_reserve is called with that capacity.
// For example, appending to a full list of capacity 4 makes the capacity 8.

// Append `val` to the end of the list. Grow the list first if it is full.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_NO_MEMORY.
ListStatus list_append(SeqList *list, int val);

// Insert `val` at index `idx` (0 <= idx <= length). The elements from idx
// onward move one position to the right and length increases by 1.
// Grow the list first if it is full.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_INDEX, LIST_ERR_NO_MEMORY.
ListStatus list_insert(SeqList *list, int idx, int val);

// Delete the element at index `idx` (0 <= idx < length). The elements after
// it move one position to the left and length decreases by 1.
// If `removed` is not NULL, the deleted value is stored into *removed.
// The capacity does not change.
// Errors: LIST_ERR_NULL_PTR (list is NULL), LIST_ERR_INDEX.
ListStatus list_delete(SeqList *list, int idx, int *removed);

// Sequential search: store the index of the first element equal to `key`
// into *idx.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_NOT_FOUND (*idx is set to -1).
ListStatus list_search(const SeqList *list, int key, int *idx);

// Binary search in a list sorted in ascending order: store the index of
// any element equal to `key` into *idx.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_NOT_FOUND (*idx is set to -1).
ListStatus list_binary_search(const SeqList *list, int key, int *idx);

// Sort the elements in ascending order.
// Errors: LIST_ERR_NULL_PTR.
ListStatus list_sort(SeqList *list);

// Append all elements of `list2` to the end of `list1`. Grow list1 first if
// it does not have enough room. list2 is not changed.
// list1 and list2 may be the same list: then the list is doubled, e.g.
// {1, 2} becomes {1, 2, 1, 2}.
// Errors: LIST_ERR_NULL_PTR, LIST_ERR_NO_MEMORY.
ListStatus list_concat(SeqList *list1, const SeqList *list2);

#endif
