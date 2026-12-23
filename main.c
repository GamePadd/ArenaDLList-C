#include <stdio.h>
#include <stdlib.h>
#include "arena.h"

int main() {
	Arena* ar = arena_create(255);
	free(ar);
	return 0;
}