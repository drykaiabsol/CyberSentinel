#include "list.h"
#include <stdio.h>
#include <assert.h>

int main(void){
    List* l = list_create();
    assert((l != NULL) && (list_empty(l)) && (list_size(l) == 0));

    list_push_back(l, 10);
    list_push_back(l, 20);
    list_push_back(l, 30);
    assert((!list_empty(l)) && (list_size(l) == 3) && (list_front(l) == 10));

    list_pop_front(l);
    assert((list_front(l) == 20) && (list_size(l) == 2));

    list_delete(&l);
    assert(l == NULL);

    printf("Tous les tests sont passes !\n");
    return 0;
}