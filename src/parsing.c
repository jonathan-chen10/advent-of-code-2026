#include "parsing.h"

#include "data_structures/arraylist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int READ_BUFFER_SIZE = 4096;

char *readline_str(FILE *file) {
    char *buffer = malloc(READ_BUFFER_SIZE * sizeof(*buffer));
    if (fgets(buffer, READ_BUFFER_SIZE * sizeof(*buffer), file) == NULL) {
        free(buffer);
        return NULL;
    }
    // remove that pesky newline
    size_t length = strlen(buffer);
    buffer[length - 1] = '\0';
    return buffer;
}

ArrayList *readline_ints(FILE *file) {
    char *line = readline_str(file);
    if (line == NULL) return NULL;
    char *current = line;
    char *endptr = 0;
    ArrayList *numsArr = malloc(sizeof(ArrayList));
    *numsArr = new_arraylist();
    while (1) {
        int *numPtr = malloc(sizeof(int));
        *numPtr = (int)strtol(current, &endptr, 10);
        if (endptr == current) {
            free(numPtr);
            break;
        }
        arraylist_insert(numsArr, numPtr);
        current = endptr;
    }
    free(line);
    return numsArr;
}

ArrayList readline_ints2D(FILE *file) {
    ArrayList arr = new_arraylist();
    while(1) {
        ArrayList *nextline = readline_ints(file);
        if (nextline == NULL) break;
        arraylist_insert(&arr, nextline);
    }
    return arr;
}

ArrayList readchars2D(FILE *file) {
    ArrayList arr = new_arraylist();
    while(1) {
        char *nextline = readline_str(file);
        if (nextline == NULL) break;
        ArrayList *nextlineArr = malloc(sizeof(ArrayList));
        *nextlineArr = arraylist_from_char_array(nextline);
        arraylist_insert(&arr, nextlineArr);
    }
    return arr;
}

int read_single_number(FILE *file) {
    char *buffer = malloc(32 * sizeof(*buffer));
    fgets(buffer, 32 * sizeof(*buffer), file);
    int result = atoi(buffer);
    free(buffer);
    return result;
}
