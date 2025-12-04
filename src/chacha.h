#ifndef CHACHA_H
#define CHACHA_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Generate a ChaCha block with a caller-specified number of rounds.
 * The function supports fractional rounds in 0.25 increments, enabling
 * configurations such as 7.25 or 7.5 rounds that are useful in cryptanalysis.
 *
 * @param key     256-bit key (32 bytes).
 * @param nonce   96-bit nonce (12 bytes).
 * @param counter Initial 32-bit block counter.
 * @param rounds  Number of rounds to execute (0-20 recommended). Must be a
 *                non-negative multiple of 0.25.
 * @param output  Output buffer for the 64-byte keystream block.
 * @return 0 on success, -1 on invalid parameters.
 */
int chacha_block_with_rounds(const uint8_t key[32], const uint8_t nonce[12],
                             uint32_t counter, double rounds,
                             uint8_t output[64]);

#ifdef __cplusplus
}
#endif

#endif  // CHACHA_H
