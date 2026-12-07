#include "array.h"

#include <stddef.h>

void reverse_in_place(ArrayInt *arr) {
    for (size_t i = 0; i < arr->length / 2; ++i) {
        int temp = arr->data[i];
        arr->data[i] = arr->data[arr->length - i - 1];
        arr->data[arr->length - i - 1] = temp;
    }
}
