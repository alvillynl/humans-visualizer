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

#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>

#define HEAP_SIZE (120 * 1024 * 1024)

void        heap_init(void);
void*       heap_alloc(uint32_t size);
void        heap_reset(void);
uint32_t    heap_used(void);

#endif
