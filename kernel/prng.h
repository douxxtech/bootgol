#pragma once

// Simple freestanding PRNG, seeded from the CPU cycle counter (RDTSC).
// No OS/libc rand() available, so this is our own tiny LCG.

/*
 * Function: read_rdtsc_low
 * ----------------------------
 * Reads the low 32 bits of the CPU's timestamp counter.
 * Used as a source of "randomness" since there's no OS entropy available.
 *
 * returns: low 32 bits of the current TSC value
 */
unsigned int read_rdtsc_low(void);

/*
 * Function: seed_rng
 * ----------------------------
 * Seeds the PRNG state.
 *
 * seed: initial seed value
 */
void seed_rng(unsigned int seed);

/*
 * Function: rand_next
 * ----------------------------
 * Generates the next pseudo-random number in the sequence.
 *
 * returns: pseudo-random value in range 0-32767
 */
unsigned int rand_next(void);

/*
 * Function: rand_int
 * ----------------------------
 * Generates a pseudo-random number within [min, max], inclusive.
 *
 * min: lower bound (inclusive)
 * max: upper bound (inclusive)
 *
 * returns: pseudo-random value between min and max
 */
unsigned int rand_int(unsigned int min, unsigned int max);