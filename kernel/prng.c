#include "prng.h"

static unsigned int rng_state;

unsigned int read_rdtsc_low(void) {
    unsigned int lo, hi;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return lo;
}

void seed_rng(unsigned int seed) {
    rng_state = seed;
}

unsigned int rand_next(void) {
    rng_state = rng_state * 1103515245 + 12345;
    return (rng_state >> 16) & 0x7FFF;
}

unsigned int rand_int(unsigned int min, unsigned int max) {
    return min + (rand_next() % (max - min + 1));
}