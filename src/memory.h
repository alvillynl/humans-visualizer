#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>

#define HEAP_SIZE (120 * 1024 * 1024)

void        heap_init(void);
void*       heap_alloc(uint32_t size);
void        heap_reset(void);
uint32_t    heap_used(void);

#endif
