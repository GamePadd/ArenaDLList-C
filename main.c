#include <stdio.h>
#include "arena.h"

int main() 
{
	Arena* ar = arena_create(255);
	arena_destroy(ar);
	return 0;
}