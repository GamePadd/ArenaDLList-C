#ifndef LIST_H
#define LIST_H

#include <stddef.h>
#include <stdbool.h>
#include "arena.h"

typedef struct List List;
typedef struct ListNode ListNode;

//return NULL if malloc err/arena == NULL or element_size is 0
NODISCARD List *list_create(Arena *arena, size_t element_size);

NODISCARD ListNode *list_push_back(List *list, const void* element);
NODISCARD ListNode *list_push_front(List *list, const void* element);

void list_pop_back(List *list, const void* element);
void list_pop_front(List *list, const void* element);

void list_remove(List *list, ListNode *node);

NODISCARD void *list_node_data(List *list, ListNode *node);
size_t list_count(const List *list);

NODISCARD ListNode *list_head(const List *list);
NODISCARD ListNode *list_tail(const List *list);
NODISCARD ListNode *list_next(const List *list);
NODISCARD ListNode *list_prev(const List *list);

#endif