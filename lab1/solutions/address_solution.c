#include <stdio.h>

int main() {
  /* Declare a variable and
     print its memory address (hexadecimal). */

  int n = 0;
  // &n gives the address of n. The %p specifier expects a void pointer.
  printf("%p\n", (void*)&n);

  return 0;
}