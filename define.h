#define DEBUG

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