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
