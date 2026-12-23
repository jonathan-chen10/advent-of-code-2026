#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "stringbuffer.h"

StringBuffer new_stringbuffer(size_t initial_capacity) {
    assert(initial_capacity != 0);
    char *data = malloc(initial_capacity * sizeof(*data));
    assert(data != NULL);
    *data = '\0';
    return (StringBuffer) { .capacity = initial_capacity, .data = data };
}

void stringbuffer_append(StringBuffer *buf, const char *str) {
    size_t current_length = strlen(buf->data);
    size_t new_length = strlen(str);
    while (current_length + new_length + 1 > buf->capacity) {
        buf->data = realloc(buf->data, 2 * buf->capacity);
        assert(buf->data != NULL);
        buf->capacity *= 2;
    }
    strncpy(&buf->data[current_length], str, new_length + 1);
}
