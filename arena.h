#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

#if defined(__clang__) || defined(__GNUC__)
	#define NODISCARD 		__attribute__((warn_unused_result))
	#define MALLOC_LIKE 	__attribute__((malloc))
#elif defined(_MSC_VER)
	#include <sal.h>
	#define NODISCARD 		_Check_return_
	#define MALLOC_LIKE 	_declspec(allocator)
#else
	#define NODISCARD
	#define MALLOC_LIKE
#endif

typedef struct Arena Arena;

//Return NULL on allocation error, capacity == 0 or an overflow occurred in the math operation
NODISCARD MALLOC_LIKE Arena *arena_create(size_t capacity);

//Return NULL if size == 0 or arena doesn't have any free space
NODISCARD void *arena_alloc(Arena* arena, size_t size);

void arena_reset(Arena *arena);
void arena_destroy(Arena *arena);

#endif