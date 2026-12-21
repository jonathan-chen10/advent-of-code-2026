#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <stdbool.h>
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
void free_arraylist_and_data(ArrayList *arr);

ArrayList arraylist_from_char_array(char *data);

void arraylist_insert(ArrayList *arr, void *el);

size_t arraylist_find(ArrayList *arr, bool (*pred)(const void *));
long arraylist_find_eq(
    ArrayList *arr, const void *target, bool (*eq)(const void *, const void *)
);
ArrayList arraylist_flatten(ArrayList arr);

#endif
