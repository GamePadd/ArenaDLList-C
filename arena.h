#ifndef ARENA_H
#define ARENA_H

#include "define.h"

typedef struct Arena Arena;

//Return NULL on allocation error, capacity == 0 or an overflow occurred in the math operation
NODISCARD MALLOC_LIKE Arena *arena_create(size_t capacity);

//Return NULL if size == 0 or arena doesn't have any free space
NODISCARD void *arena_alloc(Arena* arena, size_t size);

void arena_reset(Arena *arena);
void arena_destroy(Arena *arena);

#endif