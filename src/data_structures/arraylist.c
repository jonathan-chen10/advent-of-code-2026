#include "arraylist.h"
#include <stdlib.h>

const int DEFAULT_ARRAYLIST_SIZE = 32;

ArrayList new_arraylist(void) {
    return new_arraylist_with_size(DEFAULT_ARRAYLIST_SIZE);
}

ArrayList new_arraylist_with_size(size_t size) {
    void **ptr = malloc(size * sizeof(void *));
    ArrayList new = {
        .length = 0,
        .capacity = (size > 1) ? size : 1,
        .data = ptr
    };
    return new;
}

void free_arraylist(ArrayList *arr) {
    free(arr->data);
}

void insert(ArrayList *arr, void *el) {
    if (arr->length == arr->capacity) {
        arr->data = realloc(arr->data, 2 * arr->capacity * sizeof(void *));
        arr->capacity *= 2;
    }
    *(arr->data + arr->length) = el;
    ++arr->length;
}

