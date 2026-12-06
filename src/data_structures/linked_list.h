#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stddef.h>

typedef struct LinkedList
{
    void *val;
    struct LinkedList *next;
} LinkedList;

LinkedList *ll_build(void *car, LinkedList *cdr);

void ll_free(LinkedList *ll);

size_t ll_length(LinkedList *list);

#endif
