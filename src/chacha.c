#include "chacha.h"

#include <math.h>
#include <string.h>

static inline uint32_t rotl32(uint32_t v, int shift) {
  return (v << shift) | (v >> (32 - shift));
}

static inline void quarter_round(uint32_t *a, uint32_t *b, uint32_t *c,
                                 uint32_t *d) {
  *a += *b;
  *d ^= *a;
  *d = rotl32(*d, 16);

  *c += *d;
  *b ^= *c;
  *b = rotl32(*b, 12);

  *a += *b;
  *d ^= *a;
  *d = rotl32(*d, 8);

  *c += *d;
  *b ^= *c;
  *b = rotl32(*b, 7);
}

static void column_round_partial(uint32_t s[16], int quarters) {
  if (quarters <= 0) return;
  quarter_round(&s[0], &s[4], &s[8], &s[12]);
  if (quarters == 1) return;
  quarter_round(&s[1], &s[5], &s[9], &s[13]);
  if (quarters == 2) return;
  quarter_round(&s[2], &s[6], &s[10], &s[14]);
  if (quarters == 3) return;
  quarter_round(&s[3], &s[7], &s[11], &s[15]);
}

static void diagonal_round_partial(uint32_t s[16], int quarters) {
  if (quarters <= 0) return;
  quarter_round(&s[0], &s[5], &s[10], &s[15]);
  if (quarters == 1) return;
  quarter_round(&s[1], &s[6], &s[11], &s[12]);
  if (quarters == 2) return;
  quarter_round(&s[2], &s[7], &s[8], &s[13]);
  if (quarters == 3) return;
  quarter_round(&s[3], &s[4], &s[9], &s[14]);
}

static void column_round(uint32_t s[16]) { column_round_partial(s, 4); }
static void diagonal_round(uint32_t s[16]) { diagonal_round_partial(s, 4); }

static void apply_round(uint32_t s[16], int round_index) {
  if (round_index % 2 == 1) {
    column_round(s);
  } else {
    diagonal_round(s);
  }
}

static void apply_partial_round(uint32_t s[16], int round_index,
                                int partial_quarters) {
  if (partial_quarters <= 0) return;
  if (round_index % 2 == 1) {
    column_round_partial(s, partial_quarters);
  } else {
    diagonal_round_partial(s, partial_quarters);
  }
}

static uint32_t load_le(const uint8_t *src) {
  return (uint32_t)src[0] | ((uint32_t)src[1] << 8) |
         ((uint32_t)src[2] << 16) | ((uint32_t)src[3] << 24);
}

static void store_le(uint8_t *dst, uint32_t value) {
  dst[0] = (uint8_t)(value & 0xff);
  dst[1] = (uint8_t)((value >> 8) & 0xff);
  dst[2] = (uint8_t)((value >> 16) & 0xff);
  dst[3] = (uint8_t)((value >> 24) & 0xff);
}

static int is_valid_round_count(double rounds) {
  if (rounds < 0.0) return 0;
  double scaled = rounds * 4.0;
  double int_part;
  return modf(scaled, &int_part) == 0.0;
}

static void chacha_core(const uint32_t input[16], double rounds,
                        uint32_t output[16]) {
  uint32_t state[16];
  memcpy(state, input, sizeof(state));

  int total_rounds = (int)rounds;
  double fraction = rounds - total_rounds;
  int partial_quarters = (int)lround(fraction * 4.0);

  for (int r = 1; r <= total_rounds; ++r) {
    apply_round(state, r);
  }

  if (partial_quarters > 0) {
    apply_partial_round(state, total_rounds + 1, partial_quarters);
  }

  for (int i = 0; i < 16; ++i) {
    output[i] = state[i] + input[i];
  }
}

int chacha_block_with_rounds(const uint8_t key[32], const uint8_t nonce[12],
                             uint32_t counter, double rounds,
                             uint8_t output[64]) {
  if (!key || !nonce || !output) return -1;
  if (!is_valid_round_count(rounds)) return -1;

  const uint8_t *constants = (const uint8_t *)"expand 32-byte k";
  uint32_t input[16];

  input[0] = load_le(constants + 0);
  input[1] = load_le(constants + 4);
  input[2] = load_le(constants + 8);
  input[3] = load_le(constants + 12);

  for (int i = 0; i < 8; ++i) {
    input[4 + i] = load_le(key + 4 * i);
  }

  input[12] = counter;
  input[13] = load_le(nonce + 0);
  input[14] = load_le(nonce + 4);
  input[15] = load_le(nonce + 8);

  uint32_t out_words[16];
  chacha_core(input, rounds, out_words);

  for (int i = 0; i < 16; ++i) {
    store_le(output + 4 * i, out_words[i]);
  }

  return 0;
}
