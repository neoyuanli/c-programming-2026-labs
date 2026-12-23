#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdio.h>

// ---------------------------------------------------------------------------
// Singly linked list: a linear list stored as a chain of separately allocated
// nodes.
//
// Compare this with SeqList. A sequential list keeps its elements in one
// contiguous array, so element i can be reached immediately as data[i], but
// inserting or deleting in the middle has to shift all the following
// elements. A linked list stores every element in its own small block
// (a "node") and connects the nodes with pointers:
//
//   list.head
//      |
//      v
//   +------+      +------+      +------+
//   | data |      | data |      | data |
//   | next |----->| next |----->| next |----> NULL
//   +------+      +------+      +------+
//
// Reaching element i means walking i nodes from the head, so get/set are
// O(n) instead of O(1). Appending is O(n) too, because the struct stores only
// the head and we must walk to the last node.
//
// Inserting and deleting are the interesting part. If they took an INDEX, they
// would first have to walk to that position, which is O(n) again -- the walk
// would undo the whole advantage of the linked representation. So they take a
// PREDECESSOR instead:
//
//   ll_insert(list, prev, val)  inserts the new node AFTER `prev`, so the new
//                               node becomes prev->next. O(1).
//   ll_delete(list, prev, ...)  deletes prev->next, also in O(1).
//
// The first position is the one special case: there is no node before the
// first one, so prev == NULL means "at the head":
//
//   insert with prev == NULL:  node->next = list->head;  list->head = node;
//   delete with prev == NULL:  victim = list->head;      list->head = victim->next;
//
// In other words the old "if (idx == 0)" branch is still here, now written as
// "if (prev == NULL)". It is the price of having no dummy head node: with a
// dummy head, prev would never be NULL. A dummy head would change ll_init,
// ll_destroy, the length invariant and every test that builds a list by hand,
// so this lab keeps the simpler struct and pays one branch per operation.
//
// ll_search reports a position the same way. It stores the PREDECESSOR of the
// first matching node into *prev and returns LL_OK. When the matching node is
// the first one, *prev is NULL -- that is a valid position, not an error,
// because the status is LL_OK. When the key is absent, the status is
// LL_ERR_NOT_FOUND and *prev is left untouched. Find-then-delete therefore
// walks the list once:
//
//   ListNode *prev;
//   if (ll_search(&list, 42, &prev) == LL_OK) {
//     ll_delete(&list, prev, NULL);            // O(1)
//   }
//
// There is no dummy head node: `head` is the first real element, or NULL when
// the list is empty.
//
// Every mutating operation returns an LLStatus telling the caller whether it
// worked. Results (an element, a predecessor) are written through pointer
// parameters.
// ---------------------------------------------------------------------------

// Status codes returned by the linked list operations.
typedef enum {
  LL_OK = 0,              // success
  LL_ERR_NULL_PTR,        // a required pointer argument is NULL
  LL_ERR_NO_MEMORY,       // allocation failed, or the list would be too large
  LL_ERR_INDEX,           // index out of range, or nothing to delete there
  LL_ERR_NOT_FOUND        // the key is not in the list
} LLStatus;

// One node of the list. `next` points to the following node, or to NULL if
// this is the last node.
typedef struct ListNode {
  int data;
  struct ListNode *next;
} ListNode;

// A singly linked list of integers.
// Invariant: length is the number of nodes in the chain starting at head;
// the last node's next is NULL; the chain contains no cycles.
typedef struct {
  ListNode *head;  // first node, or NULL when the list is empty
  int length;      // number of nodes currently in the list
} LinkedList;

// If an operation fails, the list must be left exactly as it was.

// Return a short English description of `status`, e.g. "index out of range".
// For a value that is not an LLStatus, return "unknown status".
// (Already implemented in linked_list.c.)
const char *ll_status_str(LLStatus status);

// Initialize `list` as an empty list: head = NULL and length = 0.
// No memory is allocated; nodes are allocated later by append/insert.
// Errors: LL_ERR_NULL_PTR.
LLStatus ll_init(LinkedList *list);

// Free every node of `list` and reset it to head = NULL, length = 0.
// Destroying a NULL pointer or an already destroyed list does nothing.
void ll_destroy(LinkedList *list);

// Store the element at index `idx` (0 <= idx < length) into *val.
// Walks from the head, so O(n).
// Errors: LL_ERR_NULL_PTR, LL_ERR_INDEX.
LLStatus ll_get(const LinkedList *list, int idx, int *val);

// Replace the element at index `idx` (0 <= idx < length) with `val`.
// Walks from the head, so O(n).
// Errors: LL_ERR_NULL_PTR, LL_ERR_INDEX.
LLStatus ll_set(LinkedList *list, int idx, int val);

// Print all elements to the stream `out` (use stdout for the screen).
// Numbers are separated by single spaces and followed by a newline,
// e.g. "10 20 30\n". A trailing space before the newline is allowed.
// An empty list prints just "\n".
// Errors: LL_ERR_NULL_PTR.
LLStatus ll_fprint(FILE *out, const LinkedList *list);

// Append `val` to the end of the list. Allocate one new node. Walks to the
// last node, so O(n); use ll_insert if the position is already known.
// Errors: LL_ERR_NULL_PTR, LL_ERR_NO_MEMORY.
LLStatus ll_append(LinkedList *list, int val);

// Sequential search, O(n): store the PREDECESSOR of the first node whose data
// equals `key` into *prev, and return LL_OK. The matching node itself is
//
//   *prev == NULL ? list->head : (*prev)->next
//
// which is exactly the `prev` argument ll_insert and ll_delete expect, so a
// find followed by an insert or delete walks the list only once.
// When the matching node is the first one, *prev is set to NULL (LL_OK).
// On LL_ERR_NOT_FOUND *prev is left unchanged.
// Errors: LL_ERR_NULL_PTR, LL_ERR_NOT_FOUND.
LLStatus ll_search(LinkedList *list, int key, ListNode **prev);

// Insert `val` after `prev`, in O(1): the new node becomes prev->next.
// prev == NULL inserts at the head. `prev` is expected to be a node of `list`;
// the function cannot check that in O(1). Allocate one new node.
// The list is unchanged when the call fails.
// Errors: LL_ERR_NULL_PTR, LL_ERR_NO_MEMORY.
LLStatus ll_insert(LinkedList *list, ListNode *prev, int val);

// Delete the node after `prev`, in O(1), and free it. prev == NULL deletes the
// head. When there is no such node (the list is empty, or `prev` is the last
// node) nothing changes and LL_ERR_INDEX is returned. If `removed` is not
// NULL, the deleted value is stored into *removed.
// Errors: LL_ERR_NULL_PTR, LL_ERR_INDEX.
LLStatus ll_delete(LinkedList *list, ListNode *prev, int *removed);

// Reverse the list in place: the last node becomes the first, the first
// becomes the last, and no new nodes are allocated.
// Errors: LL_ERR_NULL_PTR.
LLStatus ll_reverse(LinkedList *list);

// Sort the elements in ascending order. The nodes may be relinked or their
// data values may be swapped; only the final order of the values matters.
// Errors: LL_ERR_NULL_PTR.
LLStatus ll_sort(LinkedList *list);

// Append a copy of every element of `list2` to the end of `list1`.
// The nodes are copied, not shared: after the call, list1 and list2 can be
// changed or destroyed independently. list2 is not changed.
// list1 and list2 may be the same list: then the list is doubled, e.g.
// {1, 2} becomes {1, 2, 1, 2}.
// Errors: LL_ERR_NULL_PTR, LL_ERR_NO_MEMORY.
LLStatus ll_concat(LinkedList *list1, const LinkedList *list2);

#endif
