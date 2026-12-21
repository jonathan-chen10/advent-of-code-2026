#include "arraylist.h"
#include "counter.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

IntCounter new_intcounter(void) {
    ArrayList *entries = malloc(sizeof(ArrayList));
    *entries = new_arraylist();
    IntCounter res = { entries };
    return res;
}

void free_intcounter(IntCounter *counter) {
    free_arraylist_and_data(counter->counts);
    free(counter->counts);
}

static bool intcounter_value_match(const void *a_ptr, const void *b_ptr) {
    struct IntCount *a = (struct IntCount *)a_ptr;
    struct IntCount *b = (struct IntCount *)b_ptr;
    return a->value == b->value;
}

void intcounter_insert(IntCounter *counter, int n) {
    int pos = arraylist_find_eq(
        counter->counts, &(struct IntCount){.value = n, .count = 0},
        intcounter_value_match
    );
    if (pos == -1) {
        struct IntCount *newEntry = malloc(sizeof(*newEntry));
        *newEntry = (struct IntCount){.value = n, .count = 1};
        arraylist_insert(
            counter->counts, newEntry
        );
    } else {
        (*(struct IntCount *)(counter->counts->data[pos])).count += 1;
    }
}

static int intcount_cmp(const void *a_ptr, const void *b_ptr) {
    struct IntCount *a = *(struct IntCount **)a_ptr;
    struct IntCount *b = *(struct IntCount **)b_ptr;
    return a->count - b->count;
}

int intcounter_kth_largest(IntCounter *counter, size_t k) {
    if (k > counter->counts->length) {
        fprintf(stderr, 
            "Attempted to get %luth largest element in counter of size %lu\n", 
            k, counter->counts->length
        );
        return -1;
    }
    qsort(counter->counts->data, counter->counts->length, sizeof(struct IntCount), intcount_cmp);
    return ((struct IntCount *)counter->counts->data[counter->counts->length - k])->value;
}

int intcounter_kth_smallest(IntCounter *counter, size_t k){
    if (k > counter->counts->length) {
        fprintf(stderr, 
            "Attempted to get %luth smallest element in counter of size %lu\n", 
            k, counter->counts->length
        );
        return -1;
    }
    qsort(counter->counts->data, counter->counts->length, sizeof(struct IntCount), intcount_cmp);
    return ((struct IntCount *)counter->counts->data[k - 1])->value;
}

int intcounter_get(IntCounter *ctr, int value) {
    int pos = arraylist_find_eq(
        ctr->counts, &(struct IntCount){.value = value, .count = 0},
        intcounter_value_match
    );
    if (pos == -1) {
        return 0;
    } else {
        return (*(struct IntCount *)(ctr->counts->data[pos])).count;
    }
}
