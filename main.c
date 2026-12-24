#include <stdio.h>
#include "arena.h"
#include "list.h"

typedef struct list_item_test_t {
	int 	a;
	int 	b;
	char 	c;
} list_item_test_t;

int main() 
{
	printf("============== ARENA TEST ==============\n\n");
	
	Arena* ar = arena_create(2048);
	void *test_alloc = arena_alloc(ar, 45);
	void *test_alloc2 = arena_alloc(ar, 43);
	
	//Проверка адресов
	
	printf("\ntest_alloc: %p", test_alloc);
	printf("\ntest_alloc2: %p\n", test_alloc2);
	printf("Sub beetween t2 - t1: %td\n\n", (char*)test_alloc2 - (char*)test_alloc);
	
	printf("============== LIST TEST ==============\n\n");
	
	List *list = list_create(ar, sizeof(list_item_test_t));
	
	arena_reset(ar);
	arena_destroy(ar);
	return 0;
}