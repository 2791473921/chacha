#include <stdio.h>
#include <string.h>

#include "../src/chacha.h"

static void print_block(const uint8_t block[64]) {
  for (int i = 0; i < 64; ++i) {
    printf("%02x", block[i]);
    if ((i + 1) % 16 == 0) {
      printf("\n");
    } else if ((i + 1) % 4 == 0) {
      printf(" ");
    }
  }
}

int main(void) {
  uint8_t key[32];
  uint8_t nonce[12];
  memset(key, 0, sizeof(key));
  memset(nonce, 0, sizeof(nonce));

  uint8_t block[64];

  if (chacha_block_with_rounds(key, nonce, 0, 7.25, block) != 0) {
    fprintf(stderr, "Invalid round count for 7.25\n");
    return 1;
  }

  printf("ChaCha block with 7.25 rounds:\n");
  print_block(block);

  if (chacha_block_with_rounds(key, nonce, 0, 7.5, block) != 0) {
    fprintf(stderr, "Invalid round count for 7.5\n");
    return 1;
  }

  printf("\nChaCha block with 7.5 rounds:\n");
  print_block(block);

  if (chacha_block_with_rounds(key, nonce, 0, 8, block) != 0) {
    fprintf(stderr, "Invalid round count for 8\n");
    return 1;
  }

  printf("\nChaCha block with 8 rounds:\n");
  print_block(block);

  return 0;
}
