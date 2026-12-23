#include "linked_list.h"
#include <limits.h>
#include <stdlib.h>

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
    ListNode *next = node->next;  // save next before free(node)
    free(node);
    node = next;
  }
  list->head = NULL;
  list->length = 0;
}

// Return the node at index idx. The caller must pass a valid index.
static ListNode *node_at(const LinkedList *list, int idx) {
  ListNode *node = list->head;
  for (int i = 0; i < idx; i++) {
    node = node->next;
  }
  return node;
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
  const ListNode *node = list->head;
  for (int i = 0; i < list->length; i++) {
    if (i > 0) {
      fprintf(out, " ");
    }
    fprintf(out, "%d", node->data);
    node = node->next;
  }
  fprintf(out, "\n");
  return LL_OK;
}

LLStatus ll_append(LinkedList *list, int val) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  if (list->length == INT_MAX) {
    return LL_ERR_NO_MEMORY;
  }
  ListNode *node = malloc(sizeof *node);
  if (node == NULL) {
    return LL_ERR_NO_MEMORY;
  }
  node->data = val;
  node->next = NULL;

  if (list->head == NULL) {
    list->head = node;
  } else {
    ListNode *tail = list->head;
    while (tail->next != NULL) {
      tail = tail->next;
    }
    tail->next = node;
  }
  list->length++;
  return LL_OK;
}

LLStatus ll_insert(LinkedList *list, ListNode *prev, int val) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  if (list->length == INT_MAX) {
    return LL_ERR_NO_MEMORY;
  }

  ListNode *node = malloc(sizeof *node);
  if (node == NULL) {
    return LL_ERR_NO_MEMORY;
  }
  node->data = val;

  if (prev == NULL) {
    // Insert at the head: the new node becomes the first one.
    node->next = list->head;
    list->head = node;
  } else {
    // Insert after prev. Only two pointers change: O(1).
    node->next = prev->next;
    prev->next = node;
  }
  list->length++;
  return LL_OK;
}

LLStatus ll_delete(LinkedList *list, ListNode *prev, int *removed) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }

  // The victim is the node after prev; prev == NULL means the head.
  ListNode *victim = (prev == NULL) ? list->head : prev->next;
  if (victim == NULL) {
    return LL_ERR_INDEX;  // empty list, or prev is the last node
  }

  if (prev == NULL) {
    list->head = victim->next;
  } else {
    prev->next = victim->next;
  }

  if (removed != NULL) {
    *removed = victim->data;
  }
  free(victim);
  list->length--;
  return LL_OK;
}

LLStatus ll_search(LinkedList *list, int key, ListNode **prev) {
  if (list == NULL || prev == NULL) {
    return LL_ERR_NULL_PTR;
  }
  ListNode *before = NULL;
  ListNode *node = list->head;
  while (node != NULL && node->data != key) {
    before = node;
    node = node->next;
  }
  if (node == NULL) {
    return LL_ERR_NOT_FOUND;  // *prev is left untouched
  }
  *prev = before;  // NULL when the matching node is the first one
  return LL_OK;
}

LLStatus ll_reverse(LinkedList *list) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  ListNode *prev = NULL;
  ListNode *cur = list->head;
  while (cur != NULL) {
    ListNode *next = cur->next;
    cur->next = prev;
    prev = cur;
    cur = next;
  }
  list->head = prev;
  return LL_OK;
}

LLStatus ll_sort(LinkedList *list) {
  if (list == NULL) {
    return LL_ERR_NULL_PTR;
  }
  // Insertion sort by relinking the nodes. `sorted` is a new, sorted chain;
  // the old chain is taken apart one node at a time.
  ListNode *sorted = NULL;
  ListNode *cur = list->head;
  while (cur != NULL) {
    ListNode *next = cur->next;  // save before changing cur->next

    if (sorted == NULL || cur->data < sorted->data) {
      cur->next = sorted;
      sorted = cur;
    } else {
      ListNode *p = sorted;
      while (p->next != NULL && p->next->data <= cur->data) {
        p = p->next;
      }
      cur->next = p->next;
      p->next = cur;
    }
    cur = next;
  }
  list->head = sorted;
  return LL_OK;
}

LLStatus ll_concat(LinkedList *list1, const LinkedList *list2) {
  if (list1 == NULL || list2 == NULL) {
    return LL_ERR_NULL_PTR;
  }
  // Save list2's length now: list1 and list2 may be the same list.
  int len2 = list2->length;
  if (len2 > INT_MAX - list1->length) {
    return LL_ERR_NO_MEMORY;
  }

  // Copy list2 first. Nothing is linked into list1 until the whole copy has
  // been built, so on failure list1 is unchanged, and self-concat is safe.
  ListNode *copy_head = NULL;
  ListNode *copy_tail = NULL;
  const ListNode *src = list2->head;
  for (int i = 0; i < len2; i++) {
    ListNode *node = malloc(sizeof *node);
    if (node == NULL) {
      // Free the partial copy.
      ListNode *p = copy_head;
      while (p != NULL) {
        ListNode *next = p->next;
        free(p);
        p = next;
      }
      return LL_ERR_NO_MEMORY;
    }
    node->data = src->data;
    node->next = NULL;
    if (copy_tail == NULL) {
      copy_head = node;
    } else {
      copy_tail->next = node;
    }
    copy_tail = node;
    src = src->next;
  }

  if (copy_head == NULL) {
    return LL_OK;  // list2 was empty
  }

  // Attach the copy to the end of list1.
  if (list1->head == NULL) {
    list1->head = copy_head;
  } else {
    ListNode *tail = list1->head;
    while (tail->next != NULL) {
      tail = tail->next;
    }
    tail->next = copy_head;
  }
  list1->length += len2;
  return LL_OK;
}
