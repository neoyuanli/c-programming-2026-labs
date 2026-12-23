#include "huffman.h"

#include <string.h>

int main(int argc, char *argv[]) {
  if (argc != 4 || (strcmp(argv[1], "-c") && strcmp(argv[1], "-d"))) {
    fprintf(stderr, "Usage: %s -c|-d INPUT OUTPUT\n", argv[0]);
    return 1;
  }
  if (strcmp(argv[2], argv[3]) == 0) {
    fputs("INPUT and OUTPUT must be different files.\n", stderr);
    return 1;
  }

  FILE *input = fopen(argv[2], "rb");
  if (!input) {
    perror(argv[2]);
    return 1;
  }
  FILE *output = fopen(argv[3], "wb");
  if (!output) {
    perror(argv[3]);
    fclose(input);
    return 1;
  }

  int result = strcmp(argv[1], "-c") == 0
    ? huffman_compress(input, output)
    : huffman_decompress(input, output);
  if (fclose(input) == EOF)
    result = -1;
  if (fclose(output) == EOF)
    result = -1;
  if (result != 0) {
    fputs("Huffman operation failed.\n", stderr);
    return 1;
  }
  return 0;
}
