#include "seq_list.h"
#include <limits.h>
#include <stdlib.h>

const char *list_status_str(ListStatus status) {
  switch (status) {
    case LIST_OK:
      return "success";
    case LIST_ERR_NULL_PTR:
      return "null pointer";
    case LIST_ERR_INVALID_ARG:
      return "invalid argument";
    case LIST_ERR_NO_MEMORY:
      return "out of memory";
    case LIST_ERR_INDEX:
      return "index out of range";
    case LIST_ERR_NOT_FOUND:
      return "not found";
  }
  return "unknown status";
}

ListStatus list_init(SeqList *list, int capacity) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  if (capacity <= 0) {
    return LIST_ERR_INVALID_ARG;
  }
  int *data = malloc(capacity * sizeof(int));
  if (data == NULL) {
    return LIST_ERR_NO_MEMORY;
  }
  list->data = data;
  list->length = 0;
  list->capacity = capacity;
  return LIST_OK;
}

void list_destroy(SeqList *list) {
  if (list == NULL) {
    return;
  }
  free(list->data);  // free(NULL) does nothing
  list->data = NULL;
  list->length = 0;
  list->capacity = 0;
}

ListStatus list_get(const SeqList *list, int idx, int *val) {
  if (list == NULL || val == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  if (idx < 0 || idx >= list->length) {
    return LIST_ERR_INDEX;
  }
  *val = list->data[idx];
  return LIST_OK;
}

ListStatus list_set(SeqList *list, int idx, int val) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  if (idx < 0 || idx >= list->length) {
    return LIST_ERR_INDEX;
  }
  list->data[idx] = val;
  return LIST_OK;
}

ListStatus list_fprint(FILE *out, const SeqList *list) {
  if (out == NULL || list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  for (int i = 0; i < list->length; i++) {
    if (i > 0) {
      fprintf(out, " ");
    }
    fprintf(out, "%d", list->data[i]);
  }
  fprintf(out, "\n");
  return LIST_OK;
}

ListStatus list_reserve(SeqList *list, int new_capacity) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  if (new_capacity <= list->capacity) {
    return LIST_OK;
  }
  // realloc extends the block in place if it can; otherwise it allocates a
  // new block, copies the elements and frees the old one. Keep the old
  // pointer until realloc succeeds.
  int *data = realloc(list->data, new_capacity * sizeof(int));
  if (data == NULL) {
    return LIST_ERR_NO_MEMORY;
  }
  list->data = data;
  list->capacity = new_capacity;
  return LIST_OK;
}

// Make sure the list can hold `needed` elements, doubling the capacity
// until it is large enough. On failure the list is not changed.
static ListStatus list_grow(SeqList *list, int needed) {
  if (needed <= list->capacity) {
    return LIST_OK;
  }
  int new_capacity = list->capacity > 0 ? list->capacity : 1;
  while (new_capacity < needed) {
    if (new_capacity > INT_MAX / 2) {
      return LIST_ERR_NO_MEMORY;  // doubling would overflow int
    }
    new_capacity *= 2;
  }
  return list_reserve(list, new_capacity);
}

ListStatus list_append(SeqList *list, int val) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  ListStatus status = list_grow(list, list->length + 1);
  if (status != LIST_OK) {
    return status;
  }
  list->data[list->length] = val;
  list->length++;
  return LIST_OK;
}

ListStatus list_insert(SeqList *list, int idx, int val) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  if (idx < 0 || idx > list->length) {
    return LIST_ERR_INDEX;
  }
  ListStatus status = list_grow(list, list->length + 1);
  if (status != LIST_OK) {
    return status;
  }
  for (int i = list->length - 1; i >= idx; i--) {
    list->data[i + 1] = list->data[i];  // move backwards, from the end
  }
  list->data[idx] = val;
  list->length++;
  return LIST_OK;
}

ListStatus list_delete(SeqList *list, int idx, int *removed) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  if (idx < 0 || idx >= list->length) {
    return LIST_ERR_INDEX;
  }
  if (removed != NULL) {
    *removed = list->data[idx];
  }
  for (int i = idx + 1; i < list->length; i++) {
    list->data[i - 1] = list->data[i];  // move forwards, from the front
  }
  list->length--;
  return LIST_OK;
}

ListStatus list_search(const SeqList *list, int key, int *idx) {
  if (list == NULL || idx == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  for (int i = 0; i < list->length; i++) {
    if (list->data[i] == key) {
      *idx = i;
      return LIST_OK;
    }
  }
  *idx = -1;
  return LIST_ERR_NOT_FOUND;
}

ListStatus list_binary_search(const SeqList *list, int key, int *idx) {
  if (list == NULL || idx == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  int low = 0;
  int high = list->length - 1;
  while (low <= high) {
    int mid = low + (high - low) / 2;
    if (list->data[mid] == key) {
      *idx = mid;
      return LIST_OK;
    } else if (list->data[mid] < key) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }
  *idx = -1;
  return LIST_ERR_NOT_FOUND;
}

ListStatus list_sort(SeqList *list) {
  if (list == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  // Insertion sort: insert data[i] into the sorted part data[0..i-1].
  for (int i = 1; i < list->length; i++) {
    int val = list->data[i];
    int j = i - 1;
    while (j >= 0 && list->data[j] > val) {
      list->data[j + 1] = list->data[j];
      j--;
    }
    list->data[j + 1] = val;
  }
  return LIST_OK;
}

ListStatus list_concat(SeqList *list1, const SeqList *list2) {
  if (list1 == NULL || list2 == NULL) {
    return LIST_ERR_NULL_PTR;
  }
  // list1 and list2 may be the same list, so save list2's length before
  // list1 grows, and read list2->data only after realloc may have moved it.
  int len2 = list2->length;
  if (len2 > INT_MAX - list1->length) {
    return LIST_ERR_NO_MEMORY;
  }
  ListStatus status = list_grow(list1, list1->length + len2);
  if (status != LIST_OK) {
    return status;
  }
  for (int i = 0; i < len2; i++) {
    list1->data[list1->length + i] = list2->data[i];
  }
  list1->length += len2;
  return LIST_OK;
}
