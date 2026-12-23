#define DEBUG

#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

#include "arena.h"

#if defined(_MSC_VER) && !defined(__clang__)
    #define STATIC_ASSERT static_assert
	#define max_align_t double
#else
    #define STATIC_ASSERT _Static_assert
#endif

#include <stdalign.h>
#define ALIGN_OF _Alignof(max_align_t)

#ifdef DEBUG
	#include <stdio.h>
	#define PRINT_DEBUG(...) printf(__VA_ARGS__)
#else
	#define PRINT_DEBUG(...)
#endif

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
	
	PRINT_DEBUG("[Arena]: successfully created at %p\n", (void*)arena);
	return arena;
	err_free_arena: 
		free(arena);
	err: 
		PRINT_DEBUG("[Arena]: create error\n");
		return NULL;
}

void *arena_alloc(Arena* arena, size_t size) 
{
	PRINT_DEBUG("\n[Arena]: alloc request to alloc %zu bytes\n", size);
	
	if (arena == NULL || arena->data == NULL || size == 0) { goto alloc_err; }

	if (arena->offset > SIZE_MAX - (ALIGN_OF - 1)) { goto alloc_err; }
	
	PRINT_DEBUG("\n[Arena]: Align offset from %zu to ", arena->offset);
	
	size_t offset_temp = (arena->offset + ALIGN_OF - 1) & ~(ALIGN_OF-1);
	
	PRINT_DEBUG("%zu\n", offset_temp);
	
	if (offset_temp > SIZE_MAX - size) { goto alloc_err; }
	if (offset_temp + size > arena->capacity) {goto alloc_err; }
	
	arena->offset = offset_temp;
	void* arena_ptr = (char*)arena->data + arena->offset;
	
	PRINT_DEBUG("[Arena]: alloc set pointer to %p\n", arena_ptr);
	PRINT_DEBUG("[Arena]: offset + size: %zu + ", arena->offset);
	
	arena->offset+=size;
	
	PRINT_DEBUG("%zu = %zu\n", size, arena->offset);
	
	return arena_ptr;
	
	alloc_err: return NULL;
}

void arena_reset(Arena *arena) 
{
	if (arena != NULL) { PRINT_DEBUG("[Arena]: reset %p arena\n", (void*)arena); arena->offset = 0; }
}

void arena_destroy(Arena *arena) 
{
	if (arena == NULL) { return; }
	PRINT_DEBUG("[Arena]: destroy %p arena\n", (void*)arena);
	free(arena->data);
	free(arena);
	PRINT_DEBUG("[Arena]: arena destroyed\n");
}