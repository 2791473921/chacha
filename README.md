# ChaCha Partial-Round Toolkit

This repository contains a minimal ChaCha implementation that allows you to
run an arbitrary number of rounds—including fractional counts such as 7.25 and
7.5—to support experiments like the probabilistic neutral bits (PNB) attack
from Aumasson et al. (2008).

## Reproduction outline for the PNB attack

1. **Reference parameters** – Start from the ChaCha state layout defined in the
   paper: 4 constant words, 8 key words, a 32-bit counter, and a 96-bit nonce.
2. **Partial rounds** – Drive the cipher for the exact number of rounds the
   distinguisher requires (e.g., 7.25 or 7.5) using the `chacha_block_with_rounds`
   helper, which executes quarter-round granularity.
3. **Neutral-bit search** – For a chosen-round variant, search for probabilistic
   neutral bits by flipping candidate key/state bits, propagating through the
   truncated round schedule, and measuring whether output biases remain.
4. **Filtering and key ranking** – Use the biased output bits identified by the
   distinguisher to score key candidates, iterating over more traces until a
   single key (or small set) dominates.
5. **Validation** – Once the key space is reduced, switch to a higher-round or
   full ChaCha evaluation to reject false positives and confirm the recovered
   key.

The attack steps above mirror the structure described by Aumasson, Fischer,
Meier, and Rechberger (FSE 2008) and adapt directly to the fractional-round
controls provided here.

## Building the demo

```bash
cc -std=c99 -Wall -Wextra -I./src examples/demo.c src/chacha.c -lm -o demo
```

## Running

The demo prints the first ChaCha block for 7.25, 7.5, and 8 rounds (with an
all-zero key/nonce) to illustrate partial-round usage:

```bash
./demo
```

Use the `chacha_block_with_rounds` function directly if you want to drive the
cipher with other round counts or integrate it into a distinguisher.
