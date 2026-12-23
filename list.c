#include "list.h"

struct List {
	
};

struct ListNode {
	
};

List *list_create(Arena *arena, size_t element_size) {
	
}

ListNode *list_push_back(List *list, const void* element) {
	
}

ListNode *list_push_front(List *list, const void* element) {
	
}

void list_remove(List *list, ListNode *node) {
	
}

void *list_node_data(List *list, ListNode *node) {
	
}

size_t list_count(const List *list) {
	
}

NODISCARD ListNode *list_head(const List *list) {  }
NODISCARD ListNode *list_tail(const List *list) {  }
NODISCARD ListNode *list_next(const List *list) {  }
NODISCARD ListNode *list_prev(const List *list) {  }