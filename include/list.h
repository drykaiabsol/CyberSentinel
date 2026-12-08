#ifndef __LIST_H__
#define __LIST_H__
#include <stdbool.h>

typedef struct s_list List;

List* list_create(void);

void list_delete(List**);

bool list_empty(const List*);

unsigned int list_size(const List*);

void list_push_back(List*, int);

int list_front(const List*);

void list_pop_front(List*);

#endif