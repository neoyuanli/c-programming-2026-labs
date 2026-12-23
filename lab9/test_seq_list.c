#include "seq_list.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// The tests rely on assert(); with NDEBUG defined they would silently pass.
#ifdef NDEBUG
#error "Do not compile the tests with NDEBUG defined (e.g. in Release mode)."
#endif

// Build a list directly, without calling any list_* function, so that each
// test only depends on the function it tests.
static SeqList MakeList(int capacity, const int values[], int n) {
  SeqList list;
  list.data = malloc(capacity * sizeof(int));
  assert(list.data != NULL);
  for (int i = 0; i < n; i++) {
    list.data[i] = values[i];
  }
  list.length = n;
  list.capacity = capacity;
  return list;
}

// Check that the list holds exactly the `n` values in `expected`.
static void AssertContents(const SeqList *list, const int expected[], int n) {
  assert(list->length == n);
  assert(list->length <= list->capacity);
  for (int i = 0; i < n; i++) {
    assert(list->data[i] == expected[i]);
  }
}

void TestListStatusStr() {
  assert(strcmp(list_status_str(LIST_OK), "unknown status") != 0);
  assert(strcmp(list_status_str(LIST_ERR_INDEX), "unknown status") != 0);
  // Different statuses have different descriptions
  assert(strcmp(list_status_str(LIST_OK),
                list_status_str(LIST_ERR_NO_MEMORY)) != 0);
  assert(strcmp(list_status_str((ListStatus)99), "unknown status") == 0);
  printf("Passed %s\n", __func__);
}

void TestListInit() {
  SeqList list;
  assert(list_init(&list, 5) == LIST_OK);
  assert(list.data != NULL);
  assert(list.length == 0);
  assert(list.capacity == 5);
  // All 5 slots must be usable (memory checkers catch a too-small malloc)
  for (int i = 0; i < 5; i++) {
    list.data[i] = i;
  }
  free(list.data);

  assert(list_init(&list, 0) == LIST_ERR_INVALID_ARG);
  assert(list_init(&list, -3) == LIST_ERR_INVALID_ARG);
  assert(list_init(NULL, 5) == LIST_ERR_NULL_PTR);
  printf("Passed %s\n", __func__);
}

void TestListDestroy() {
  SeqList list = MakeList(4, (int[]){1, 2}, 2);
  list_destroy(&list);
  assert(list.data == NULL);
  assert(list.length == 0 && list.capacity == 0);

  // Destroying twice, or destroying NULL, is safe
  list_destroy(&list);
  list_destroy(NULL);
  printf("Passed %s\n", __func__);
}

void TestListGet() {
  SeqList list = MakeList(4, (int[]){10, 20, 30}, 3);
  int val = 0;

  assert(list_get(&list, 0, &val) == LIST_OK && val == 10);
  assert(list_get(&list, 1, &val) == LIST_OK && val == 20);
  assert(list_get(&list, 2, &val) == LIST_OK && val == 30);

  // Out of range (index == length is not valid): val is not touched
  val = 777;
  assert(list_get(&list, 3, &val) == LIST_ERR_INDEX && val == 777);
  assert(list_get(&list, -1, &val) == LIST_ERR_INDEX && val == 777);
  assert(list_get(NULL, 0, &val) == LIST_ERR_NULL_PTR);
  assert(list_get(&list, 0, NULL) == LIST_ERR_NULL_PTR);

  // The list is not changed
  AssertContents(&list, (int[]){10, 20, 30}, 3);
  free(list.data);
  printf("Passed %s\n", __func__);
}

void TestListSet() {
  SeqList list = MakeList(4, (int[]){10, 20, 30}, 3);

  assert(list_set(&list, 1, 25) == LIST_OK);
  AssertContents(&list, (int[]){10, 25, 30}, 3);
  assert(list_set(&list, 0, -1) == LIST_OK);
  assert(list_set(&list, 2, 35) == LIST_OK);
  AssertContents(&list, (int[]){-1, 25, 35}, 3);

  // Out of range (index == length is not valid): list unchanged
  assert(list_set(&list, 3, 40) == LIST_ERR_INDEX);
  assert(list_set(&list, -1, 40) == LIST_ERR_INDEX);
  assert(list_set(NULL, 0, 40) == LIST_ERR_NULL_PTR);
  AssertContents(&list, (int[]){-1, 25, 35}, 3);

  free(list.data);
  printf("Passed %s\n", __func__);
}

// Print the list into a temporary file and read the first line back.
static void FprintToBuffer(const SeqList *list, char *buffer, int size) {
  FILE *fp = tmpfile();
  assert(fp != NULL);
  assert(list_fprint(fp, list) == LIST_OK);
  rewind(fp);
  buffer[0] = '\0';
  char *line = fgets(buffer, size, fp);
  assert(line != NULL);
  fclose(fp);
}

void TestListFprint() {
  char buffer[100];

  SeqList list = MakeList(3, (int[]){10, 20, 30}, 3);
  FprintToBuffer(&list, buffer, sizeof(buffer));
  // A trailing space before the newline is allowed
  assert(strcmp(buffer, "10 20 30\n") == 0 ||
         strcmp(buffer, "10 20 30 \n") == 0);

  SeqList one = MakeList(1, (int[]){-7}, 1);
  FprintToBuffer(&one, buffer, sizeof(buffer));
  assert(strcmp(buffer, "-7\n") == 0 || strcmp(buffer, "-7 \n") == 0);

  // Empty list prints just a newline
  one.length = 0;
  FprintToBuffer(&one, buffer, sizeof(buffer));
  assert(strcmp(buffer, "\n") == 0);

  assert(list_fprint(NULL, &list) == LIST_ERR_NULL_PTR);
  assert(list_fprint(stdout, NULL) == LIST_ERR_NULL_PTR);

  free(list.data);
  free(one.data);
  printf("Passed %s\n", __func__);
}

void TestListReserve() {
  SeqList list = MakeList(4, (int[]){10, 20, 30}, 3);

  // Grow to exactly the requested capacity, keeping the elements
  assert(list_reserve(&list, 10) == LIST_OK);
  assert(list.capacity == 10);
  AssertContents(&list, (int[]){10, 20, 30}, 3);
  // All 10 slots must be usable
  for (int i = 3; i < 10; i++) {
    list.data[i] = i;
  }

  // A smaller or equal capacity changes nothing
  int *old_data = list.data;
  assert(list_reserve(&list, 10) == LIST_OK);
  assert(list_reserve(&list, 2) == LIST_OK);
  assert(list.capacity == 10 && list.data == old_data);
  AssertContents(&list, (int[]){10, 20, 30}, 3);

  // A big jump, like 1000 -> 2000
  assert(list_reserve(&list, 2000) == LIST_OK);
  assert(list.capacity == 2000);
  AssertContents(&list, (int[]){10, 20, 30}, 3);
  list.data[1999] = 1;

  assert(list_reserve(NULL, 10) == LIST_ERR_NULL_PTR);
  free(list.data);

  // Growing a destroyed list (data == NULL, capacity == 0)
  SeqList empty = {NULL, 0, 0};
  assert(list_reserve(&empty, 3) == LIST_OK);
  assert(empty.data != NULL && empty.capacity == 3 && empty.length == 0);
  free(empty.data);

  printf("Passed %s\n", __func__);
}

void TestListAppend() {
  SeqList list = MakeList(1, NULL, 0);

  // The capacity doubles each time the list is full: 1 -> 2 -> 4 -> 8
  int expected_capacity[] = {1, 2, 4, 4, 8};
  for (int i = 0; i < 5; i++) {
    assert(list_append(&list, (i + 1) * 100) == LIST_OK);
    assert(list.length == i + 1);
    assert(list.capacity == expected_capacity[i]);
  }
  AssertContents(&list, (int[]){100, 200, 300, 400, 500}, 5);

  // Many appends: old elements must survive every reallocation
  for (int i = 0; i < 1000; i++) {
    assert(list_append(&list, i) == LIST_OK);
  }
  assert(list.length == 1005);
  assert(list.capacity == 1024);
  assert(list.data[0] == 100 && list.data[4] == 500);
  for (int i = 0; i < 1000; i++) {
    assert(list.data[5 + i] == i);
  }

  assert(list_append(NULL, 1) == LIST_ERR_NULL_PTR);
  free(list.data);
  printf("Passed %s\n", __func__);
}

void TestListInsert() {
  SeqList list = MakeList(6, (int[]){10, 20, 30}, 3);

  // Insert at beginning
  assert(list_insert(&list, 0, 5) == LIST_OK);
  AssertContents(&list, (int[]){5, 10, 20, 30}, 4);

  // Insert in middle
  assert(list_insert(&list, 2, 15) == LIST_OK);
  AssertContents(&list, (int[]){5, 10, 15, 20, 30}, 5);

  // Insert at end (index == length)
  assert(list_insert(&list, list.length, 40) == LIST_OK);
  AssertContents(&list, (int[]){5, 10, 15, 20, 30, 40}, 6);
  assert(list.capacity == 6);  // still fits, no growth

  // Invalid index: list unchanged
  assert(list_insert(&list, 7, 99) == LIST_ERR_INDEX);
  assert(list_insert(&list, -1, 99) == LIST_ERR_INDEX);
  AssertContents(&list, (int[]){5, 10, 15, 20, 30, 40}, 6);
  assert(list.capacity == 6);

  // The list is full: inserting doubles the capacity
  assert(list_insert(&list, 1, 7) == LIST_OK);
  AssertContents(&list, (int[]){5, 7, 10, 15, 20, 30, 40}, 7);
  assert(list.capacity == 12);

  assert(list_insert(NULL, 0, 1) == LIST_ERR_NULL_PTR);
  free(list.data);

  // Insert into an empty list
  SeqList empty = MakeList(1, NULL, 0);
  assert(list_insert(&empty, 0, 7) == LIST_OK);
  AssertContents(&empty, (int[]){7}, 1);
  free(empty.data);
  printf("Passed %s\n", __func__);
}

void TestListDelete() {
  SeqList list = MakeList(5, (int[]){10, 20, 30, 40}, 4);
  int removed = 0;

  // Delete from middle (index 1)
  assert(list_delete(&list, 1, &removed) == LIST_OK);
  assert(removed == 20);
  AssertContents(&list, (int[]){10, 30, 40}, 3);

  // Delete from beginning; `removed` may be NULL
  assert(list_delete(&list, 0, NULL) == LIST_OK);
  AssertContents(&list, (int[]){30, 40}, 2);

  // Invalid index (index == length): list unchanged, removed untouched
  removed = 777;
  assert(list_delete(&list, 2, &removed) == LIST_ERR_INDEX);
  assert(list_delete(&list, -1, &removed) == LIST_ERR_INDEX);
  assert(removed == 777);
  AssertContents(&list, (int[]){30, 40}, 2);

  // Delete from end, then the last remaining element
  assert(list_delete(&list, list.length - 1, &removed) == LIST_OK);
  assert(removed == 40);
  assert(list_delete(&list, 0, &removed) == LIST_OK);
  assert(removed == 30);
  assert(list.length == 0);
  assert(list.capacity == 5);  // capacity does not shrink

  // Delete from an empty list
  assert(list_delete(&list, 0, &removed) == LIST_ERR_INDEX);
  assert(list_delete(NULL, 0, &removed) == LIST_ERR_NULL_PTR);

  free(list.data);
  printf("Passed %s\n", __func__);
}

void TestListSearch() {
  SeqList list = MakeList(4, (int[]){10, 20, 30}, 3);
  int idx = 0;

  assert(list_search(&list, 10, &idx) == LIST_OK && idx == 0);
  assert(list_search(&list, 20, &idx) == LIST_OK && idx == 1);
  assert(list_search(&list, 30, &idx) == LIST_OK && idx == 2);
  assert(list_search(&list, 99, &idx) == LIST_ERR_NOT_FOUND && idx == -1);
  assert(list_search(NULL, 10, &idx) == LIST_ERR_NULL_PTR);
  assert(list_search(&list, 10, NULL) == LIST_ERR_NULL_PTR);
  free(list.data);

  // Duplicates: return the first occurrence
  SeqList dup = MakeList(4, (int[]){4, 7, 7, 7}, 4);
  assert(list_search(&dup, 7, &idx) == LIST_OK && idx == 1);
  free(dup.data);

  // Empty list
  SeqList empty = MakeList(1, NULL, 0);
  assert(list_search(&empty, 10, &idx) == LIST_ERR_NOT_FOUND && idx == -1);
  free(empty.data);
  printf("Passed %s\n", __func__);
}

void TestListBinarySearch() {
  SeqList list = MakeList(5, (int[]){5, 10, 15, 20, 25}, 5);
  int idx = 0;

  // Every index can be found
  for (int i = 0; i < list.length; i++) {
    assert(list_binary_search(&list, list.data[i], &idx) == LIST_OK);
    assert(idx == i);
  }

  // Not found: in the middle, below the minimum, above the maximum
  assert(list_binary_search(&list, 17, &idx) == LIST_ERR_NOT_FOUND);
  assert(idx == -1);
  assert(list_binary_search(&list, 1, &idx) == LIST_ERR_NOT_FOUND);
  assert(list_binary_search(&list, 30, &idx) == LIST_ERR_NOT_FOUND);
  assert(list_binary_search(NULL, 5, &idx) == LIST_ERR_NULL_PTR);
  assert(list_binary_search(&list, 5, NULL) == LIST_ERR_NULL_PTR);
  free(list.data);

  // Even length
  SeqList even = MakeList(4, (int[]){2, 4, 6, 8}, 4);
  for (int i = 0; i < even.length; i++) {
    assert(list_binary_search(&even, even.data[i], &idx) == LIST_OK);
    assert(idx == i);
  }
  assert(list_binary_search(&even, 5, &idx) == LIST_ERR_NOT_FOUND);
  free(even.data);

  // Single element and empty list
  SeqList one = MakeList(1, (int[]){42}, 1);
  assert(list_binary_search(&one, 42, &idx) == LIST_OK && idx == 0);
  assert(list_binary_search(&one, 41, &idx) == LIST_ERR_NOT_FOUND);
  assert(list_binary_search(&one, 43, &idx) == LIST_ERR_NOT_FOUND);
  one.length = 0;
  assert(list_binary_search(&one, 42, &idx) == LIST_ERR_NOT_FOUND);
  free(one.data);
  printf("Passed %s\n", __func__);
}

// Sort `values` with list_sort and compare with `sorted`.
static void CheckSort(const int values[], const int sorted[], int n) {
  SeqList list = MakeList(n > 0 ? n : 1, values, n);
  assert(list_sort(&list) == LIST_OK);
  AssertContents(&list, sorted, n);
  free(list.data);
}

void TestListSort() {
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

  assert(list_sort(NULL) == LIST_ERR_NULL_PTR);
  printf("Passed %s\n", __func__);
}

void TestListConcat() {
  SeqList list1 = MakeList(10, (int[]){1, 2}, 2);
  SeqList list2 = MakeList(5, (int[]){3, 4}, 2);

  // Enough room: no growth
  assert(list_concat(&list1, &list2) == LIST_OK);
  AssertContents(&list1, (int[]){1, 2, 3, 4}, 4);
  assert(list1.capacity == 10);
  // list2 is unchanged
  AssertContents(&list2, (int[]){3, 4}, 2);

  // Concatenating an empty list changes nothing
  SeqList empty = MakeList(1, NULL, 0);
  assert(list_concat(&list1, &empty) == LIST_OK);
  AssertContents(&list1, (int[]){1, 2, 3, 4}, 4);

  // Concatenating onto an empty list
  assert(list_concat(&empty, &list2) == LIST_OK);
  AssertContents(&empty, (int[]){3, 4}, 2);
  assert(empty.capacity == 2);  // 1 -> 2

  assert(list_concat(NULL, &list2) == LIST_ERR_NULL_PTR);
  assert(list_concat(&list1, NULL) == LIST_ERR_NULL_PTR);
  free(list1.data);
  free(empty.data);

  // Not enough room: the capacity doubles until everything fits (2 -> 8)
  SeqList small = MakeList(2, (int[]){1, 2}, 2);
  SeqList big = MakeList(5, (int[]){3, 4, 5, 6, 7}, 5);
  assert(list_concat(&small, &big) == LIST_OK);
  AssertContents(&small, (int[]){1, 2, 3, 4, 5, 6, 7}, 7);
  assert(small.capacity == 8);
  free(big.data);

  // Concatenating a list with itself (its array may move while growing)
  assert(list_concat(&small, &small) == LIST_OK);
  AssertContents(&small,
                 (int[]){1, 2, 3, 4, 5, 6, 7, 1, 2, 3, 4, 5, 6, 7}, 14);
  assert(small.capacity == 16);
  free(small.data);

  free(list2.data);
  printf("Passed %s\n", __func__);
}

int main() {
  TestListStatusStr();
  TestListInit();
  TestListDestroy();
  TestListGet();
  TestListSet();
  TestListFprint();
  TestListReserve();
  TestListAppend();
  TestListInsert();
  TestListDelete();
  TestListSearch();
  TestListBinarySearch();
  TestListSort();
  TestListConcat();

  printf("\nAll tests passed!\n");
  return 0;
}
