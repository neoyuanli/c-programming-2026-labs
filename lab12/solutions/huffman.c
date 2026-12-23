#include "huffman.h"

#include <stdint.h>

#define SYMBOLS 256
#define MAX_NODES (2 * SYMBOLS - 1)

static const unsigned char magic[] = {'H', 'U', 'F', '1'};

typedef struct {
  uint64_t weight;
  int parent;
  int left;
  int right;
} Node;

static int least_root(const Node nodes[], int count) {
  int best = -1;
  for (int i = 0; i < count; ++i) {
    if (nodes[i].weight && nodes[i].parent == -1 &&
        (best == -1 || nodes[i].weight < nodes[best].weight))
      best = i;
  }
  return best;
}

static int build_tree(const uint32_t frequencies[], Node nodes[]) {
  for (int i = 0; i < SYMBOLS; ++i)
    nodes[i] = (Node){frequencies[i], -1, -1, -1};

  int count = SYMBOLS;
  for (;;) {
    int left = least_root(nodes, count);
    if (left == -1)
      return -1;
    nodes[left].parent = count;
    int right = least_root(nodes, count);
    if (right == -1) {
      nodes[left].parent = -1;
      return left;
    }
    nodes[right].parent = count;
    nodes[count] = (Node){nodes[left].weight + nodes[right].weight,
                          -1, left, right};
    ++count;
  }
}

static int write_header(FILE *output, const uint32_t frequencies[]) {
  if (fwrite(magic, 1, sizeof magic, output) != sizeof magic)
    return -1;
  for (int i = 0; i < SYMBOLS; ++i) {
    for (int shift = 0; shift < 32; shift += 8) {
      if (fputc((frequencies[i] >> shift) & 0xff, output) == EOF)
        return -1;
    }
  }
  return 0;
}

static int read_header(FILE *input, uint32_t frequencies[]) {
  for (size_t i = 0; i < sizeof magic; ++i) {
    if (fgetc(input) != magic[i])
      return -1;
  }
  for (int i = 0; i < SYMBOLS; ++i) {
    frequencies[i] = 0;
    for (int shift = 0; shift < 32; shift += 8) {
      int byte = fgetc(input);
      if (byte == EOF)
        return -1;
      frequencies[i] |= (uint32_t)byte << shift;
    }
  }
  return 0;
}

int huffman_compress(FILE *input, FILE *output) {
  uint32_t frequencies[SYMBOLS] = {0};
  int byte;
  while ((byte = fgetc(input)) != EOF) {
    if (frequencies[byte] == UINT32_MAX)
      return -1;
    ++frequencies[byte];
  }
  if (ferror(input) || fseek(input, 0, SEEK_SET) != 0 ||
      write_header(output, frequencies) != 0)
    return -1;

  Node nodes[MAX_NODES];
  int root = build_tree(frequencies, nodes);
  if (root < SYMBOLS)
    return 0;

  /* Each code is stored backwards, from leaf to root. */
  unsigned char codes[SYMBOLS][SYMBOLS - 1];
  int lengths[SYMBOLS] = {0};
  for (int i = 0; i < SYMBOLS; ++i) {
    for (int node = i; nodes[node].parent != -1; ) {
      int parent = nodes[node].parent;
      codes[i][lengths[i]++] = nodes[parent].right == node;
      node = parent;
    }
  }

  unsigned int packed = 0;
  int used = 0;
  while ((byte = fgetc(input)) != EOF) {
    for (int i = lengths[byte]; i > 0; --i) {
      packed = (packed << 1) | codes[byte][i - 1];
      if (++used == 8) {
        if (fputc(packed, output) == EOF)
          return -1;
        packed = 0;
        used = 0;
      }
    }
  }
  if (used != 0 && fputc(packed << (8 - used), output) == EOF)
    return -1;
  return ferror(input) ? -1 : 0;
}

int huffman_decompress(FILE *input, FILE *output) {
  uint32_t frequencies[SYMBOLS];
  if (read_header(input, frequencies) != 0)
    return -1;

  Node nodes[MAX_NODES];
  int root = build_tree(frequencies, nodes);
  if (root == -1)
    return 0;

  int packed = 0;
  int remaining = 0;
  for (uint64_t i = 0; i < nodes[root].weight; ++i) {
    int node = root;
    while (node >= SYMBOLS) {
      if (remaining == 0) {
        packed = fgetc(input);
        if (packed == EOF)
          return -1;
        remaining = 8;
      }
      int bit = (packed >> --remaining) & 1;
      node = bit ? nodes[node].right : nodes[node].left;
    }
    if (fputc(node, output) == EOF)
      return -1;
  }
  return 0;
}
