#include "parsing.h"

#include "data_structures/array.h"
#include "data_structures/conversion.h"
#include "data_structures/linked_list.h"

#include <stdio.h>
#include <stdlib.h>

const int READ_BUFFER_SIZE = 4096;

char *readline_str(FILE *file) {
    char *buffer = malloc(READ_BUFFER_SIZE * sizeof(*buffer));
    fgets(buffer, READ_BUFFER_SIZE * sizeof(*buffer), file);
    return buffer;
}

ArrayInt readline_ints(FILE *file) {
    char *line = readline_str(file);
    char *current = line;
    char *endptr = 0;
    LinkedList *nums = NULL;
    while (1) {
        int nextNumber = (int)strtol(current, &endptr, 10);
        if (endptr == current) break;
        current = endptr;
        int *linkedListValue = malloc(sizeof(&nextNumber));
        *linkedListValue = nextNumber;
        LinkedList *newNums = ll_build((void *)linkedListValue, nums);
        nums = newNums;
    }
    free(line);
    ArrayInt numsArr = to_array_int(nums);
    ll_free(nums);
    return numsArr;
}

int read_single_number(FILE *file) {
    char *buffer = malloc(32 * sizeof(*buffer));
    fgets(buffer, sizeof(buffer), file);
    int result = atoi(buffer);
    free(buffer);
    return result;
}
