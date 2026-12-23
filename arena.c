#include <assert.h>
#include <stdlib.h>
#include "arena.h"

#if defined(_MSC_VER) && !defined(__clang__)
    #define STATIC_ASSERT static_assert
#else
    #define STATIC_ASSERT _Static_assert
#endif

#define ALIGN_UP 8

STATIC_ASSERT((ALIGN_UP & (ALIGN_UP-1)) == 0, "Align is not power of two");

typedef struct Arena {
	void *data;
	size_t capacity;
	size_t offset;
} Arena;

Arena *arena_create(size_t capacity) 
{
	Arena *arena = NULL;
	
	if (capacity == 0) { goto err; }
	
	arena = malloc(sizeof(*arena));
	if (arena == NULL) { goto err; }
	arena->data = malloc(capacity);
	if (arena->data == NULL) { goto err_free_arena; }
	
	arena->capacity = capacity;
	arena->offset = 0;
	
	return arena;
	err_free_arena: free(arena);
	err: return NULL;
}

void *arena_alloc(Arena* arena, size_t size) 
{
	if (arena == NULL || arena->data == NULL || size == 0) { goto alloc_err; }
	
	
	
	alloc_err: return NULL;
}

void arena_reset(Arena *arena) 
{
	if (arena != NULL) { arena->offset = 0; }
}

void arena_destroy(Arena *arena) 
{
	if (arena == NULL) { return; }
	free(arena->data);
	free(arena);
}