#ifndef STRINGBUFFER_H
#define STRINGBUFFER_H

#include <stddef.h>

// A null-terminated string buffer.
typedef struct StringBuffer
{
    size_t capacity;
    char *data;
} StringBuffer;

StringBuffer new_stringbuffer(size_t initial_capacity);
void stringbuffer_append(StringBuffer *buf, const char *str);

#endif
