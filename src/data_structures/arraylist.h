#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <stddef.h>

// General purpose but bad locality. Should be fine for now.
typedef struct ArrayList
{
    size_t length;
    size_t capacity;
    void **data;
} ArrayList;

ArrayList new_arraylist(void);
ArrayList new_arraylist_with_size(size_t size);
void free_arraylist(ArrayList *arr);


void insert(ArrayList *arr, void *el);

#endif
