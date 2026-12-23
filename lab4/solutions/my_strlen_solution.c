#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// The following library functions are NOT allowed in my_strlen.
// Any call to them inside my_strlen will cause a compile error.
#define strlen  DO_NOT_USE_strlen
#define strnlen DO_NOT_USE_strnlen
#define strchr  DO_NOT_USE_strchr
#define strrchr DO_NOT_USE_strrchr
#define memchr  DO_NOT_USE_memchr

// Returns the length of the C string `s`, i.e., the number of characters
// before the terminating null character '\0'. The null character itself
// is not counted.
//
// Notes:
//   - The length is measured in bytes (chars). A multi-byte UTF-8
//     character such as a Chinese character counts as several bytes.
//   - The function must not modify the string.
//   - Do not call strlen or any other library function; count the
//     characters yourself with a loop.
//
// Returns -1 if s is NULL.
int my_strlen(const char* s) {
  if (s == NULL) {
    return -1;
  }

  // Walk the string until the terminating '\0', counting characters.
  int len = 0;
  while (s[len] != '\0') {
    len++;
  }
  return len;
}

// Library functions are allowed again in the test code below.
#undef strlen
#undef strnlen
#undef strchr
#undef strrchr
#undef memchr

void TestCase1() {
  // Test Case 1: A simple word
  assert(my_strlen("hello") == 5);
  printf("Passed %s\n", __func__);
}

void TestCase2() {
  // Test Case 2: The empty string has length 0
  assert(my_strlen("") == 0);
  printf("Passed %s\n", __func__);
}

void TestCase3() {
  // Test Case 3: A single character
  assert(my_strlen("a") == 1);
  assert(my_strlen(" ") == 1);
  printf("Passed %s\n", __func__);
}

void TestCase4() {
  // Test Case 4: Spaces, digits, and punctuation are ordinary characters
  assert(my_strlen("Hello, World!") == 13);
  assert(my_strlen("  2 + 2 = 4  ") == 13);
  printf("Passed %s\n", __func__);
}

void TestCase5() {
  // Test Case 5: Escape sequences each count as ONE character
  assert(my_strlen("\n") == 1);
  assert(my_strlen("a\tb\nc") == 5);
  assert(my_strlen("\\") == 1);  // a single backslash
  printf("Passed %s\n", __func__);
}

void TestCase6() {
  // Test Case 6: The string ends at the FIRST null character
  assert(my_strlen("abc\0def") == 3);
  char buf[10] = {'x', 'y', '\0', 'z', 'z', 'z', 'z', 'z', 'z', '\0'};
  assert(my_strlen(buf) == 2);
  printf("Passed %s\n", __func__);
}

void TestCase7() {
  // Test Case 7: A pointer into the middle of a string
  const char* s = "programming";
  assert(my_strlen(s + 3) == 8);   // "gramming"
  assert(my_strlen(s + 11) == 0);  // points at the '\0'
  printf("Passed %s\n", __func__);
}

void TestCase8() {
  // Test Case 8: A string stored in a char array that is larger than needed
  char buf[100] = "C language";
  assert(my_strlen(buf) == 10);
  buf[1] = '\0';  // truncate the string to "C"
  assert(my_strlen(buf) == 1);
  printf("Passed %s\n", __func__);
}

void TestCase9() {
  // Test Case 9: Multi-byte UTF-8 characters are counted in bytes.
  // "\xe4\xbd\xa0\xe5\xa5\xbd" is the UTF-8 encoding of a two-character
  // Chinese greeting (3 bytes per character).
  assert(my_strlen("\xe4\xbd\xa0\xe5\xa5\xbd") == 6);
  printf("Passed %s\n", __func__);
}

void TestCase10() {
  // Test Case 10: NULL input is invalid
  assert(my_strlen(NULL) == -1);
  printf("Passed %s\n", __func__);
}

void TestCase11() {
  // Test Case 11: A long string built at runtime
  int n = 1000000;
  char* s = (char*) malloc(n + 1);
  assert(s != NULL);
  for (int i = 0; i < n; i++) {
    s[i] = 'a' + i % 26;
  }
  s[n] = '\0';
  assert(my_strlen(s) == n);
  free(s);
  printf("Passed %s (length %d)\n", __func__, n);
}

void TestCase12() {
  // Test Case 12: Agree with the standard strlen on a variety of strings,
  // and do not modify the input
  const char* samples[] = {
    "", "x", "Fudan", "The quick brown fox jumps over the lazy dog",
    "line1\nline2\n", "tab\there", "1234567890", "~!@#$%^&*()_+"
  };
  int count = sizeof(samples) / sizeof(samples[0]);
  for (int i = 0; i < count; i++) {
    char copy[64];
    strcpy(copy, samples[i]);
    assert(my_strlen(copy) == (int)strlen(samples[i]));
    assert(strcmp(copy, samples[i]) == 0);
  }
  printf("Passed %s\n", __func__);
}

int main() {
  TestCase1();
  TestCase2();
  TestCase3();
  TestCase4();
  TestCase5();
  TestCase6();
  TestCase7();
  TestCase8();
  TestCase9();
  TestCase10();
  TestCase11();
  TestCase12();
  printf("\nAll tests passed!\n");
  return 0;
}