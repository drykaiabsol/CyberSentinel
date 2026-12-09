#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct s_element{
    int value;
    struct s_element* previous;
    struct s_element* next;
}Element;

struct s_list{
    Element* sentinel;
    unsigned int size;
};

List* list_create(void){
    List* l = malloc(sizeof(List));
    l->sentinel = malloc(sizeof(Element));
    l->size = 0;
    l->sentinel->next = l->sentinel;
    l->sentinel->previous = l->sentinel;

    return l;
}

bool list_empty(const List* l){
    assert(l != NULL);
    return l->size == 0;
}

unsigned int list_size(const List* l){
    assert(l != NULL);
    return l->size;
}

int list_front(const List* l){
    assert((l != NULL) && !list_empty(l));
    return l->sentinel->next->value;
}

void list_push_back(List* l, int v){
    assert(l != NULL);
    Element* e = malloc(sizeof(Element));
    e->value = v;
    e->next = l->sentinel;
    e->previous = l->sentinel->previous;
    e->previous->next = e;
    l->sentinel->previous = e;
    l->size++;
}

void list_pop_front(List* l){
    assert((l != NULL) && (!list_empty(l)));
    Element* e = l->sentinel->next;
    l->sentinel->next = e->next;
    e->next->previous = l->sentinel;
    free(e);
    l->size--;
}

void list_delete(List** l){
    assert(l != NULL && *l != NULL);
    while(!list_empty(*l)){
        list_pop_front(*l);
    }
    free((*l)->sentinel);
    free(*l);
    *l = NULL;
}