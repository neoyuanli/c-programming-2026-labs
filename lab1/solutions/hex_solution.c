#include <stdio.h>

int main() {
  /* Input an integer N. Print its hexadecimal representation.
     E.g.
     Input: 77
     Output: 4d
  */

  int n;
  if (scanf("%d", &n) != 1) {
    return 1;
  }

  // %x prints an unsigned integer in lowercase hexadecimal.
  printf("%x\n", (unsigned int)n);

  return 0;
}