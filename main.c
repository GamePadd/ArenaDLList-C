#include <stdio.h>
#include "arena.h"
#include "list.h"

int main() 
{
	Arena* ar = arena_create(255);
	
	void *test_alloc = arena_alloc(ar, 65);
	void *test_alloc2 = arena_alloc(ar, 43);
	
	//Проверка адресов
	
	printf("\ntest_alloc: %p", test_alloc);
	printf("\ntest_alloc2: %p\n", test_alloc2);
	printf("Sub beetween t2 - t1: %td\n\n", (char*)test_alloc2 - (char*)test_alloc);
	
	arena_reset(ar);
	arena_destroy(ar);
	return 0;
}