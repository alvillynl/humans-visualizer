#ifndef PRNG_H
#define PRNG_H

#include <stdint.h>

typedef struct {
    uint32_t state;
} PRNG;

void        prng_seed(PRNG* rng, uint32_t seed);
uint32_t    prng_next(PRNG* rng);
int         prng_range(PRNG* rng, int max);

#endif
