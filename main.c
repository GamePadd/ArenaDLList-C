#include <stdio.h>
#include "arena.h"

int main() 
{
	Arena* ar = arena_create(255);
	if (ar == NULL) { printf("[Arena]: create error\n"); }
	else { printf("[Arena]: successfully created at %p\n", (void*)ar); }
	arena_destroy(ar);
	return 0;
}