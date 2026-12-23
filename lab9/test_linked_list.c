#include "linked_list.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// The tests rely on assert(); with NDEBUG defined they would silently pass.
#ifdef NDEBUG
#error "Do not compile the tests with NDEBUG defined (e.g. in Release mode)."
#endif

// Build a list directly, without calling any ll_* function, so that each test
// only depends on the function it tests. The nodes are prepended while walking
// backwards through `values`, which keeps the original order.
static LinkedList MakeList(const int values[], int n) {
  LinkedList list;
  list.head = NULL;
  list.length = 0;
  for (int i = n - 1; i >= 0; i--) {
    ListNode *node = malloc(sizeof *node);
    assert(node != NULL);
    node->data = values[i];
    node->next = list.head;
    list.head = node;
    list.length++;
  }
  return list;
}

// Free the nodes directly, again without calling any ll_* function.
static void FreeList(LinkedList *list) {
  ListNode *node = list->head;
  while (node != NULL) {
    ListNode *next = node->next;
    free(node);
    node = next;
  }
  list->head = NULL;
  list->length = 0;
}

// The last node, or NULL when the list is empty. Appending with
// ll_insert(list, LastNode(&list), val) needs one walk; the node is the
// predecessor that ll_insert expects for "at the end".
static ListNode *LastNode(LinkedList *list) {
  ListNode *node = list->head;
  while (node != NULL && node->next != NULL) {
    node = node->next;
  }
  return node;
}

// Check that the list holds exactly the `n` values in `expected`, and that the
// chain ends at NULL (no extra nodes, and length agrees with the chain).
static void AssertContents(const LinkedList *list, const int expected[], int n) {
  assert(list->length == n);
  const ListNode *node = list->head;
  for (int i = 0; i < n; i++) {
    assert(node != NULL);
    assert(node->data == expected[i]);
    node = node->next;
  }
  assert(node == NULL);
}

void TestLLStatusStr() {
  assert(strcmp(ll_status_str(LL_OK), "unknown status") != 0);
  assert(strcmp(ll_status_str(LL_ERR_INDEX), "unknown status") != 0);
  // Different statuses have different descriptions
  assert(strcmp(ll_status_str(LL_OK),
                ll_status_str(LL_ERR_NO_MEMORY)) != 0);
  assert(strcmp(ll_status_str((LLStatus)99), "unknown status") == 0);
  printf("Passed %s\n", __func__);
}

void TestLLInit() {
  LinkedList list;
  assert(ll_init(&list) == LL_OK);
  assert(list.head == NULL);
  assert(list.length == 0);

  // Initializing an already empty list is harmless
  assert(ll_init(&list) == LL_OK);
  assert(list.head == NULL && list.length == 0);

  assert(ll_init(NULL) == LL_ERR_NULL_PTR);
  printf("Passed %s\n", __func__);
}

void TestLLDestroy() {
  LinkedList list = MakeList((int[]){1, 2, 3}, 3);
  ll_destroy(&list);
  assert(list.head == NULL);
  assert(list.length == 0);

  // Destroying twice, or destroying NULL, is safe
  ll_destroy(&list);
  ll_destroy(NULL);
  printf("Passed %s\n", __func__);
}

void TestLLGet() {
  LinkedList list = MakeList((int[]){10, 20, 30}, 3);
  int val = 0;

  assert(ll_get(&list, 0, &val) == LL_OK && val == 10);
  assert(ll_get(&list, 1, &val) == LL_OK && val == 20);
  assert(ll_get(&list, 2, &val) == LL_OK && val == 30);

  // Out of range (index == length is not valid): val is not touched
  val = 777;
  assert(ll_get(&list, 3, &val) == LL_ERR_INDEX && val == 777);
  assert(ll_get(&list, -1, &val) == LL_ERR_INDEX && val == 777);
  assert(ll_get(NULL, 0, &val) == LL_ERR_NULL_PTR);
  assert(ll_get(&list, 0, NULL) == LL_ERR_NULL_PTR);

  // The list is not changed
  AssertContents(&list, (int[]){10, 20, 30}, 3);
  FreeList(&list);
  printf("Passed %s\n", __func__);
}

void TestLLSet() {
  LinkedList list = MakeList((int[]){10, 20, 30}, 3);

  assert(ll_set(&list, 1, 25) == LL_OK);
  AssertContents(&list, (int[]){10, 25, 30}, 3);
  assert(ll_set(&list, 0, -1) == LL_OK);
  assert(ll_set(&list, 2, 35) == LL_OK);
  AssertContents(&list, (int[]){-1, 25, 35}, 3);

  // Out of range (index == length is not valid): list unchanged
  assert(ll_set(&list, 3, 40) == LL_ERR_INDEX);
  assert(ll_set(&list, -1, 40) == LL_ERR_INDEX);
  assert(ll_set(NULL, 0, 40) == LL_ERR_NULL_PTR);
  AssertContents(&list, (int[]){-1, 25, 35}, 3);

  FreeList(&list);
  printf("Passed %s\n", __func__);
}

// Print the list into a temporary file and read the first line back.
static void FprintToBuffer(const LinkedList *list, char *buffer, int size) {
  FILE *fp = tmpfile();
  assert(fp != NULL);
  assert(ll_fprint(fp, list) == LL_OK);
  rewind(fp);
  buffer[0] = '\0';
  char *line = fgets(buffer, size, fp);
  assert(line != NULL);
  fclose(fp);
}

void TestLLFprint() {
  char buffer[100];

  LinkedList list = MakeList((int[]){10, 20, 30}, 3);
  FprintToBuffer(&list, buffer, sizeof(buffer));
  // A trailing space before the newline is allowed
  assert(strcmp(buffer, "10 20 30\n") == 0 ||
         strcmp(buffer, "10 20 30 \n") == 0);

  LinkedList one = MakeList((int[]){-7}, 1);
  FprintToBuffer(&one, buffer, sizeof(buffer));
  assert(strcmp(buffer, "-7\n") == 0 || strcmp(buffer, "-7 \n") == 0);

  // Empty list prints just a newline
  FreeList(&one);
  FprintToBuffer(&one, buffer, sizeof(buffer));
  assert(strcmp(buffer, "\n") == 0);

  assert(ll_fprint(NULL, &list) == LL_ERR_NULL_PTR);
  assert(ll_fprint(stdout, NULL) == LL_ERR_NULL_PTR);

  FreeList(&list);
  printf("Passed %s\n", __func__);
}

void TestLLAppend() {
  LinkedList list = MakeList(NULL, 0);

  for (int i = 0; i < 5; i++) {
    assert(ll_append(&list, (i + 1) * 100) == LL_OK);
    assert(list.length == i + 1);
  }
  AssertContents(&list, (int[]){100, 200, 300, 400, 500}, 5);

  // Many appends: every node must remain reachable
  for (int i = 0; i < 1000; i++) {
    assert(ll_append(&list, i) == LL_OK);
  }
  assert(list.length == 1005);
  assert(list.head != NULL);
  assert(list.head->data == 100);
  assert(list.head->next->data == 200);
  // Walk the chain directly: the first 5 values, then 0 .. 999, then NULL.
  const ListNode *node = list.head;
  for (int i = 0; i < 5; i++) {
    assert(node != NULL);
    node = node->next;
  }
  for (int i = 0; i < 1000; i++) {
    assert(node != NULL);
    assert(node->data == i);
    node = node->next;
  }
  assert(node == NULL);

  assert(ll_append(NULL, 1) == LL_ERR_NULL_PTR);
  FreeList(&list);
  printf("Passed %s\n", __func__);
}

void TestLLInsert() {
  LinkedList list = MakeList((int[]){10, 20, 30}, 3);

  // prev == NULL inserts at the head: the one special case.
  assert(ll_insert(&list, NULL, 5) == LL_OK);
  AssertContents(&list, (int[]){5, 10, 20, 30}, 4);

  // Insert after a node we already hold: 15 goes between 10 and 20, in O(1).
  ListNode *n10 = list.head->next;
  assert(n10->data == 10);
  assert(ll_insert(&list, n10, 15) == LL_OK);
  AssertContents(&list, (int[]){5, 10, 15, 20, 30}, 5);
  assert(n10->next->data == 15 && n10->next->next->data == 20);

  // Insert at the end: prev is the last node, whose next is NULL.
  ListNode *last = LastNode(&list);
  assert(last->data == 30 && last->next == NULL);
  assert(ll_insert(&list, last, 40) == LL_OK);
  AssertContents(&list, (int[]){5, 10, 15, 20, 30, 40}, 6);
  assert(last->next->data == 40 && last->next->next == NULL);

  // A NULL list cannot be changed; the list is untouched on failure.
  assert(ll_insert(NULL, NULL, 1) == LL_ERR_NULL_PTR);
  assert(ll_insert(NULL, last, 1) == LL_ERR_NULL_PTR);
  AssertContents(&list, (int[]){5, 10, 15, 20, 30, 40}, 6);

  FreeList(&list);

  // Insert into an empty list: there is only prev == NULL.
  LinkedList empty = MakeList(NULL, 0);
  assert(ll_insert(&empty, NULL, 7) == LL_OK);
  AssertContents(&empty, (int[]){7}, 1);
  FreeList(&empty);
  printf("Passed %s\n", __func__);
}

void TestLLDelete() {
  LinkedList list = MakeList((int[]){10, 20, 30, 40}, 4);
  int removed = 0;

  // Delete the first element: prev == NULL, the one special case.
  assert(ll_delete(&list, NULL, &removed) == LL_OK);
  assert(removed == 10);
  AssertContents(&list, (int[]){20, 30, 40}, 3);

  // Search once (O(n)), delete in O(1): ll_search already returns the
  // predecessor that ll_delete wants, so there is no second walk.
  ListNode *prev;
  assert(ll_search(&list, 30, &prev) == LL_OK);
  assert(prev == list.head && prev->next->data == 30);
  assert(ll_delete(&list, prev, NULL) == LL_OK);  // removed may be NULL
  AssertContents(&list, (int[]){20, 40}, 2);
  // `prev` is the node 20, which survives; it now points at 40.
  assert(prev == list.head && prev->next != NULL && prev->next->data == 40);

  // Delete the last node: prev is the node before it.
  assert(ll_delete(&list, list.head, &removed) == LL_OK);
  assert(removed == 40);
  AssertContents(&list, (int[]){20}, 1);
  assert(list.head->next == NULL);

  // ... and then the only node, through prev == NULL again.
  assert(ll_delete(&list, NULL, &removed) == LL_OK);
  assert(removed == 20);
  assert(list.length == 0 && list.head == NULL);

  // Nothing to delete: empty list, or prev is the last node.
  removed = 777;
  assert(ll_delete(&list, NULL, &removed) == LL_ERR_INDEX);
  assert(removed == 777);
  assert(ll_delete(NULL, NULL, NULL) == LL_ERR_NULL_PTR);
  assert(list.length == 0 && list.head == NULL);

  LinkedList one = MakeList((int[]){9}, 1);
  assert(ll_delete(&one, one.head, &removed) == LL_ERR_INDEX);
  AssertContents(&one, (int[]){9}, 1);
  FreeList(&one);

  FreeList(&list);
  printf("Passed %s\n", __func__);
}

// Delete every node equal to `value`. With a predecessor interface this costs
// some bookkeeping: after a delete `prev` must NOT advance (the following node
// is now prev->next), and prev == NULL has to move along the head.
static void RemoveAll(LinkedList *list, int value) {
  ListNode *prev = NULL;
  for (;;) {
    ListNode *cur = (prev == NULL) ? list->head : prev->next;
    if (cur == NULL) {
      break;
    }
    if (cur->data == value) {
      assert(ll_delete(list, prev, NULL) == LL_OK);
      // Do not advance: prev->next is already the following node.
    } else {
      prev = cur;
    }
  }
}

void TestLLRemoveAll() {
  LinkedList list = MakeList((int[]){7, 1, 7, 2, 7}, 5);

  RemoveAll(&list, 7);
  AssertContents(&list, (int[]){1, 2}, 2);

  // A value that is absent changes nothing.
  RemoveAll(&list, 9);
  AssertContents(&list, (int[]){1, 2}, 2);

  // Removing every element leaves an empty list, head == NULL.
  RemoveAll(&list, 1);
  RemoveAll(&list, 2);
  AssertContents(&list, NULL, 0);
  assert(list.head == NULL);

  // Head-only runs, including runs of duplicates at the front.
  LinkedList run = MakeList((int[]){5, 5, 5, 6, 5}, 5);
  RemoveAll(&run, 5);
  AssertContents(&run, (int[]){6}, 1);

  FreeList(&run);
  FreeList(&list);
  printf("Passed %s\n", __func__);
}

void TestLLSearch() {
  LinkedList list = MakeList((int[]){10, 20, 30}, 3);
  ListNode not_prev;
  ListNode *prev = &not_prev;  // sentinel: *prev must be overwritten on success

  // Found at the head: *prev is NULL, and that is success, not an error.
  assert(ll_search(&list, 10, &prev) == LL_OK);
  assert(prev == NULL);
  assert(list.head->data == 10);

  // Found in the middle: *prev is the node before the match, so the matching
  // node is prev->next.
  assert(ll_search(&list, 20, &prev) == LL_OK);
  assert(prev == list.head && prev->next->data == 20);

  assert(ll_search(&list, 30, &prev) == LL_OK);
  assert(prev == list.head->next && prev->next->data == 30);
  assert(prev->next->next == NULL);

  // Not found: LL_ERR_NOT_FOUND, and *prev is left untouched.
  prev = &not_prev;
  assert(ll_search(&list, 99, &prev) == LL_ERR_NOT_FOUND);
  assert(prev == &not_prev);

  // Errors, and an empty list (also "not found").
  assert(ll_search(NULL, 10, &prev) == LL_ERR_NULL_PTR);
  assert(ll_search(&list, 10, NULL) == LL_ERR_NULL_PTR);
  LinkedList empty = MakeList(NULL, 0);
  assert(ll_search(&empty, 10, &prev) == LL_ERR_NOT_FOUND);
  assert(prev == &not_prev);
  FreeList(&empty);

  // Duplicates: the first occurrence, so its predecessor is the head.
  LinkedList dup = MakeList((int[]){4, 7, 7, 7}, 4);
  assert(ll_search(&dup, 7, &prev) == LL_OK);
  assert(prev == dup.head && prev->next->data == 7);

  // Searching does not change the list.
  AssertContents(&dup, (int[]){4, 7, 7, 7}, 4);
  FreeList(&dup);
  FreeList(&list);
  printf("Passed %s\n", __func__);
}

void TestLLReverse() {
  LinkedList list = MakeList((int[]){1, 2, 3, 4}, 4);

  assert(ll_reverse(&list) == LL_OK);
  AssertContents(&list, (int[]){4, 3, 2, 1}, 4);
  assert(list.length == 4);

  // Reversing twice restores the original order
  assert(ll_reverse(&list) == LL_OK);
  AssertContents(&list, (int[]){1, 2, 3, 4}, 4);

  // Single element and empty list
  LinkedList one = MakeList((int[]){42}, 1);
  assert(ll_reverse(&one) == LL_OK);
  AssertContents(&one, (int[]){42}, 1);

  LinkedList empty = MakeList(NULL, 0);
  assert(ll_reverse(&empty) == LL_OK);
  AssertContents(&empty, NULL, 0);

  assert(ll_reverse(NULL) == LL_ERR_NULL_PTR);

  FreeList(&list);
  FreeList(&one);
  FreeList(&empty);
  printf("Passed %s\n", __func__);
}

// Sort `values` with ll_sort and compare with `sorted`.
static void CheckSort(const int values[], const int sorted[], int n) {
  LinkedList list = MakeList(values, n);
  assert(ll_sort(&list) == LL_OK);
  AssertContents(&list, sorted, n);
  assert(list.length == n);
  FreeList(&list);
}

void TestLLSort() {
  CheckSort((int[]){3, 1, 4, 2}, (int[]){1, 2, 3, 4}, 4);
  // Duplicates
  CheckSort((int[]){5, 2, 2, 1}, (int[]){1, 2, 2, 5}, 4);
  // Empty and single element
  CheckSort(NULL, NULL, 0);
  CheckSort((int[]){42}, (int[]){42}, 1);
  // Already sorted, reverse order, and negative numbers
  CheckSort((int[]){1, 2, 3, 4, 5}, (int[]){1, 2, 3, 4, 5}, 5);
  CheckSort((int[]){5, 4, 3, 2, 1}, (int[]){1, 2, 3, 4, 5}, 5);
  CheckSort((int[]){0, -3, 8, -10, 2}, (int[]){-10, -3, 0, 2, 8}, 5);

  assert(ll_sort(NULL) == LL_ERR_NULL_PTR);
  printf("Passed %s\n", __func__);
}

void TestLLConcat() {
  LinkedList list1 = MakeList((int[]){1, 2}, 2);
  LinkedList list2 = MakeList((int[]){3, 4}, 2);

  assert(ll_concat(&list1, &list2) == LL_OK);
  AssertContents(&list1, (int[]){1, 2, 3, 4}, 4);
  // list2 is unchanged
  AssertContents(&list2, (int[]){3, 4}, 2);

  // The nodes must be copies, not shared: changing list2 changes only list2
  assert(list1.head != list2.head);
  list2.head->data = 99;
  AssertContents(&list2, (int[]){99, 4}, 2);
  AssertContents(&list1, (int[]){1, 2, 3, 4}, 4);

  // Freeing list2's nodes must leave list1 intact
  FreeList(&list2);
  AssertContents(&list1, (int[]){1, 2, 3, 4}, 4);

  // Concatenating an empty list changes nothing
  LinkedList empty = MakeList(NULL, 0);
  assert(ll_concat(&list1, &empty) == LL_OK);
  AssertContents(&list1, (int[]){1, 2, 3, 4}, 4);

  // Concatenating onto an empty list copies all the nodes
  assert(ll_concat(&empty, &list1) == LL_OK);
  AssertContents(&empty, (int[]){1, 2, 3, 4}, 4);
  assert(empty.head != list1.head);

  assert(ll_concat(NULL, &list1) == LL_ERR_NULL_PTR);
  assert(ll_concat(&list1, NULL) == LL_ERR_NULL_PTR);

  // Concatenating a list with itself doubles it without corrupting the chain
  LinkedList self = MakeList((int[]){1, 2}, 2);
  assert(ll_concat(&self, &self) == LL_OK);
  AssertContents(&self, (int[]){1, 2, 1, 2}, 4);
  assert(self.length == 4);

  FreeList(&list1);
  FreeList(&empty);
  FreeList(&self);
  printf("Passed %s\n", __func__);
}

// If you are working through the lab step by step, run the whole program: the
// first failing assert tells you which function to work on next. You can also
// comment out tests for functions you have not written yet.
int main() {
  TestLLStatusStr();
  TestLLInit();
  TestLLDestroy();
  TestLLGet();
  TestLLSet();
  TestLLFprint();
  TestLLAppend();
  TestLLInsert();
  TestLLDelete();
  TestLLRemoveAll();
  TestLLSearch();
  TestLLReverse();
  TestLLSort();
  TestLLConcat();

  printf("\nAll tests passed!\n");
  return 0;
}
