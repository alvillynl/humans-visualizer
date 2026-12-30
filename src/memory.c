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

#include "memory.h"

static uint8_t heap[HEAP_SIZE];
static uint32_t heap_ptr = 0;

void heap_init(void) {
    heap_ptr = 0;
}

void* heap_alloc(uint32_t size) {
    size = (size + 7) & ~7u;
    if (heap_ptr + size > HEAP_SIZE) return 0;
    void* ptr = &heap[heap_ptr];
    heap_ptr += size;
    return ptr;
}

void heap_reset(void) {
    heap_ptr = 0;
}

uint32_t heap_used(void) {
    return heap_ptr;
}
