#include "linked_list.h"
#include <limits.h>
#include <stdlib.h>

// Read linked_list.h first: it describes what each function should do.
//
// A position is identified by its PREDECESSOR: ll_insert and ll_delete act on
// the node after `prev`, and prev == NULL means "at the head". ll_search hands
// back that same predecessor, so find + insert/delete touches each node once.
//
// These functions are already written: ll_status_str, ll_init, ll_destroy,
// ll_get, ll_set and ll_fprint. You may add your own static helpers below if
// you want (for example one that walks to the last node).

static ListNode *node_at(const LinkedList *list, int idx) {
  ListNode *node = list->head;
  while (idx-- > 0) {
    node = node->next;
  }
  return node;
}

// Already implemented for you: use it to print a readable error message,
// e.g. printf("insert failed: %s\n", ll_status_str(status));
const char *ll_status_str(LLStatus status) {
  switch (status) {
    case LL_OK:
      return "success";
    case LL_ERR_NULL_PTR:
      return "null pointer";
    case LL_ERR_NO_MEMORY:
      return "out of memory";
    case LL_ERR_INDEX:
      return "index out of range";
    case LL_ERR_NOT_FOUND:
      return "not found";
  }
  return "unknown status";
}

// Implemented as a model: an empty list needs no allocation.
LLStatus ll_init(LinkedList *list) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  list->head = NULL;
  list->length = 0;
  return LL_OK;
}

void ll_destroy(LinkedList *list) {
  if (list == NULL) {
    return;
  }
  ListNode *node = list->head;
  while (node != NULL) {
    ListNode *next = node->next;  // save it before free(node)
    free(node);
    node = next;
  }
  list->head = NULL;
  list->length = 0;
}

LLStatus ll_get(const LinkedList *list, int idx, int *val) {
  if (list == NULL || val == NULL) {
    return LL_ERR_NULL_PTR;
  }
  if (idx < 0 || idx >= list->length) {
    return LL_ERR_INDEX;
  }
  *val = node_at(list, idx)->data;
  return LL_OK;
}

LLStatus ll_set(LinkedList *list, int idx, int val) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  if (idx < 0 || idx >= list->length) {
    return LL_ERR_INDEX;
  }
  node_at(list, idx)->data = val;
  return LL_OK;
}

LLStatus ll_fprint(FILE *out, const LinkedList *list) {
  if (out == NULL || list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  for (const ListNode *node = list->head; node != NULL; node = node->next) {
    if (node != list->head) {
      fputc(' ', out);
    }
    fprintf(out, "%d", node->data);
  }
  fputc('\n', out);
  return LL_OK;
}

LLStatus ll_append(LinkedList *list, int val) {
  // TODO: check list. Allocate one node with malloc, then walk from
  // list->head to the last node and attach the new node after it. An empty
  // list gets the node as its head. Then length++.
  // On malloc failure return LL_ERR_NO_MEMORY and leave the list unchanged.
  return LL_OK;
}

LLStatus ll_search(LinkedList *list, int key, ListNode **prev) {
  // TODO: check list and prev. Walk the chain, keeping the previous node in a
  // local variable. When the data matches, store that previous node into
  // *prev and return LL_OK. The match may be the first node: then *prev is
  // NULL. If the key is not found, return LL_ERR_NOT_FOUND and do NOT touch
  // *prev.
  return LL_OK;
}

LLStatus ll_insert(LinkedList *list, ListNode *prev, int val) {
  // TODO: check list. Allocate the node first, so a malloc failure leaves the
  // list unchanged. prev == NULL inserts at the head; otherwise the new node
  // goes right after prev. Then length++.
  return LL_OK;
}

LLStatus ll_delete(LinkedList *list, ListNode *prev, int *removed) {
  // TODO: check list. The victim is prev->next, or list->head when prev is
  // NULL. If there is no such node (empty list, or prev is the last node),
  // return LL_ERR_INDEX and change nothing. Otherwise unlink the victim, save
  // its data into *removed when that is not NULL, free it, then length--.
  return LL_OK;
}

LLStatus ll_reverse(LinkedList *list) {
  // TODO: reverse the links in place. The classic loop uses three pointers:
  //   prev = NULL; cur = list->head;
  //   while (cur != NULL) {
  //     next = cur->next;
  //     cur->next = prev;
  //     prev = cur;
  //     cur = next;
  //   }
  //   list->head = prev;
  // No new nodes are allocated and length does not change.
  return LL_OK;
}

LLStatus ll_sort(LinkedList *list) {
  // TODO: sort the elements in ascending order. Either insertion-sort the
  // data values (like list_sort in solutions/seq_list.c), or take the nodes
  // out of the chain one by one and relink them into a sorted chain. Only the
  // final order of the values matters.
  return LL_OK;
}

LLStatus ll_concat(LinkedList *list1, const LinkedList *list2) {
  // TODO: check list1 and list2. Append COPIES of list2's nodes to list1:
  // do not simply link list2->head at the end of list1, or the two lists
  // share nodes and a later destroy frees them twice. Build the whole copy
  // first and link it only at the end, so a malloc failure leaves list1
  // unchanged. list1 and list2 may be the same list (then it doubles), so
  // read list2->length before list1 changes.
  return LL_OK;
}
