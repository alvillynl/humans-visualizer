#include "prng.h"

void prng_seed(PRNG* rng, uint32_t seed) {
    rng->state = seed ? seed : 1;
}

uint32_t prng_next(PRNG* rng) {
    rng->state = rng->state * 1103515245u + 12345u;
    return rng->state;
}

int prng_range(PRNG* rng, int max) {
    return (int)(prng_next(rng) % (uint32_t)max);
}
