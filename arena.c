#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
#include "arena.h"

#if defined(_MSC_VER) && !defined(__clang__)
    #define STATIC_ASSERT static_assert
	#define max_align_t double
#else
    #define STATIC_ASSERT _Static_assert
#endif

#include <stdalign.h>
#define ALIGN_OF _Alignof(max_align_t)

STATIC_ASSERT((ALIGN_OF & (ALIGN_OF-1)) == 0, "Align is not power of two");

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

	if (arena->offset > SIZE_MAX - ALIGN_OF - 1) { goto alloc_err; }
	
	arena->offset = (arena->offset + ALIGN_OF - 1) & ~(ALIGN_OF-1);
	
	if (arena->offset > SIZE_MAX - size) { goto alloc_err; }
	if (arena->offset + size > arena->capacity) {goto alloc_err; }
	
	void* arena_ptr = (char*)arena->data + arena->offset;
	arena->offset+=size;
	
	return arena_ptr;
	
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