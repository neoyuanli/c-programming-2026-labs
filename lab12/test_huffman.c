#include "huffman.h"

#include <assert.h>
#include <stdio.h>

/* Compress, decompress, compare bytes, and check the compression ratio. */
static void test_text_file(const char *filename) {
  FILE *input = fopen(filename, "rb");
  FILE *compressed = tmpfile();
  FILE *restored = tmpfile();

  assert(input != NULL);
  assert(compressed != NULL);
  assert(restored != NULL);

  assert(huffman_compress(input, compressed) == 0);
  assert(fflush(compressed) == 0);

  long original_size;
  assert(fseek(input, 0, SEEK_END) == 0);
  original_size = ftell(input);
  assert(original_size > 0);

  long compressed_size = ftell(compressed);
  assert(compressed_size >= 0);
  assert((double)compressed_size / original_size <= 0.70);

  assert(fseek(compressed, 0, SEEK_SET) == 0);
  assert(huffman_decompress(compressed, restored) == 0);
  assert(fflush(restored) == 0);
  assert(fseek(input, 0, SEEK_SET) == 0);
  assert(fseek(restored, 0, SEEK_SET) == 0);

  /* Compare one byte at a time; both files must end together. */
  int original_byte;
  int restored_byte;
  do {
    original_byte = fgetc(input);
    restored_byte = fgetc(restored);
    assert(original_byte == restored_byte);
  } while (original_byte != EOF);

  printf("Passed %s (%.2f%%)\n", filename,
         100.0 * compressed_size / original_size);
  fclose(input);
  fclose(compressed);
  fclose(restored);
}

int main(void) {
  test_text_file("texts/hamlet.txt");
  test_text_file("texts/macbeth.txt");
  test_text_file("texts/romeo-and-juliet.txt");
  puts("All Huffman text tests passed.");
  return 0;
}
