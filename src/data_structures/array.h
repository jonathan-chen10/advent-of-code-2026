#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>

typedef struct ArrayInt
{
    size_t length;
    int *data;
} ArrayInt;

typedef struct ArrayInt2D
{
    size_t length;
    ArrayInt *data;
} ArrayInt2D;

void reverse_in_place(ArrayInt *arr);

#endif
