#include "list.h"
#include "arena.h"

#include <stdlib.h>
#include <string.h>

struct ListNode {
	void *data;
	ListNode *next;
	ListNode *prev;
};

struct List {
	ListNode *head;
	ListNode *tail;
	size_t element_size;
	Arena *arena;
};

List *list_create(Arena *arena, size_t element_size) {
	List *list = NULL;
	
	if (arena == NULL || element_size == 0) { goto list_create_err; }
	
	list = arena_alloc(arena, sizeof(*list));
	if(list == NULL) { goto list_create_err; }
	
	memset(list, 0, sizeof(*list)); //Head/Tail is NULL
	
	list->arena = arena;
	list->element_size = element_size;
	
	PRINT_DEBUG("[List]: created list %p\n", (void*)list);
	
	return list;
	
	list_create_err:
		PRINT_DEBUG("[List]: error create list\n");
		return NULL;
}

//Push/Pop

ListNode *list_push_back(List *list, const void* element) {
	
}

ListNode *list_push_front(List *list, const void* element) {
	
}

void list_pop_back(List *list, const void* element) {
	
}

void list_pop_front(List *list, const void* element) {
	
}

void list_remove(List *list, ListNode *node) {
	
}

//Get info

void *list_node_data(List *list, ListNode *node) {
	
}

size_t list_count(const List *list) {
	
}

//Getters

ListNode *list_head(const List *list) {  }
ListNode *list_tail(const List *list) {  }
ListNode *list_next(const List *list) {  }
ListNode *list_prev(const List *list) {  }