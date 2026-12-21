#include "arraylist.h"
#include <stdbool.h>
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
void free_arraylist_and_data(ArrayList *arr) {
    for (size_t i = 0; i < arr->length; ++i) {
        free(arr->data[i]);
    }
    free(arr->data);
}
void free_arraylist_and_data2D(ArrayList *arr) {
    for (size_t i = 0; i < arr->length; ++i) {
        free_arraylist_and_data(arr->data[i]);
        free(arr->data[i]);
    }
    free(arr->data);
}

ArrayList arraylist_from_char_array(char *data) {
    size_t size = 0;
    while (data[size] != '\0' && data[size] != '\n') ++size;
    void **ptrs = malloc(size * sizeof(void *));
    for (size_t i = 0; i < size; ++i) {
        ptrs[i] = data + i * sizeof(char);
    }
    return (ArrayList) { 
        .capacity = size > 0 ? size : 1, 
        .length = size, 
        .data = ptrs
    };
}

void arraylist_insert(ArrayList *arr, void *el) {
    if (arr->length == arr->capacity) {
        arr->data = realloc(arr->data, 2 * arr->capacity * sizeof(void *));
        arr->capacity *= 2;
    }
    *(arr->data + arr->length) = el;
    ++arr->length;
}

size_t arraylist_find(ArrayList *arr, bool (*pred)(const void *)) {
    for (size_t i = 0; i < arr->length; ++i) {
        if (pred(arr->data[i])) return i;
    }
    return -1;
}

long arraylist_find_eq(
    ArrayList *arr, const void *target, bool (*eq)(const void *, const void *)
) {
    for (size_t i = 0; i < arr->length; ++i) {
        if (eq(arr->data[i], target)) return i;
    }
    return -1;
}

ArrayList arraylist_flatten(ArrayList arr) {
    ArrayList res =  new_arraylist();
    for (size_t i = 0; i < arr.length; ++i) {
        ArrayList * current_row = (ArrayList *)(arr.data[i]);
        for (size_t j = 0; j < current_row->length; ++j) {
            arraylist_insert(&res, current_row->data[j]);
        }
    }
    return res;
}

