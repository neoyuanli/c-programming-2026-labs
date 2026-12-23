#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdio.h>

/*
 * Compress all bytes from input into output. The caller must open two
 * distinct files in binary read ("rb") and binary write ("wb") mode,
 * respectively, with both streams positioned at the start of their files.
 * The input must support fseek so it can be reread after counting frequencies.
 * Returns 0 on success or -1 on an I/O error, a seek failure, or a frequency
 * that exceeds the format's limit.
 * The caller closes both streams and checks the result of fclose(output)
 * regardless of the return value.
 *
 * Example (inside main):
 *   FILE *input = fopen("texts/hamlet.txt", "rb");
 *   if (input == NULL)
 *     return 1;
 *   FILE *output = fopen("hamlet.huf", "wb");
 *   if (output == NULL) {
 *     fclose(input);
 *     return 1;
 *   }
 *   int result = huffman_compress(input, output);
 *   fclose(input);
 *   if (fclose(output) == EOF)
 *     result = -1;
 *   return result == 0 ? 0 : 1;
 */
int huffman_compress(FILE *input, FILE *output);

/*
 * Read a Huffman archive from input and write the restored bytes to output.
 * The caller must open two distinct files in binary read ("rb") and binary
 * write ("wb") mode, respectively. Position input at the archive header
 * and output at the start of the output file.
 * Returns 0 on success or -1 on an I/O error, an invalid header, or a
 * truncated bitstream.
 * The caller closes both streams and checks the result of fclose(output)
 * regardless of the return value.
 *
 * Example (inside main):
 *   FILE *input = fopen("hamlet.huf", "rb");
 *   if (input == NULL)
 *     return 1;
 *   FILE *output = fopen("hamlet.restored.txt", "wb");
 *   if (output == NULL) {
 *     fclose(input);
 *     return 1;
 *   }
 *   int result = huffman_decompress(input, output);
 *   fclose(input);
 *   if (fclose(output) == EOF)
 *     result = -1;
 *   return result == 0 ? 0 : 1;
 */
int huffman_decompress(FILE *input, FILE *output);

#endif
