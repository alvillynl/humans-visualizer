/*
 * Сopyright 2026 Kamertone (Concept)
 * Copyright 2026 Alvillynl (Implementation)
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * 
 *     http://www.apache.org/licenses/LICENSE-2.0
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
*/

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
