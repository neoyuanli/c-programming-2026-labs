#include "seq_list.h"
#include <limits.h>
#include <stdlib.h>

// Read seq_list.h first: it describes what each function should do.
// You may write your own helper functions in this file
// (for example one that doubles the capacity when the list is full).

// Already implemented for you: use it to print a readable error message,
// e.g. printf("insert failed: %s\n", list_status_str(status));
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

ListStatus list_append(SeqList *list, int val) {
  // TODO: implement this function
  return LIST_OK;
}

ListStatus list_insert(SeqList *list, int idx, int val) {
  // TODO: implement this function
  return LIST_OK;
}

ListStatus list_delete(SeqList *list, int idx, int *removed) {
  // TODO: implement this function
  return LIST_OK;
}

ListStatus list_search(const SeqList *list, int key, int *idx) {
  // TODO: implement this function
  return LIST_OK;
}

ListStatus list_binary_search(const SeqList *list, int key, int *idx) {
  // TODO: implement this function
  return LIST_OK;
}

ListStatus list_sort(SeqList *list) {
  // TODO: implement this function
  return LIST_OK;
}

ListStatus list_concat(SeqList *list1, const SeqList *list2) {
  // TODO: implement this function
  return LIST_OK;
}
