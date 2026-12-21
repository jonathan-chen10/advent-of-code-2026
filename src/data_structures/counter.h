#ifndef COUNTER_H
#define COUNTER_H

#include "arraylist.h"

struct IntCount {
    int value;
    int count;
};

// We won't use a hash table for now, maybe we will need to later
typedef struct IntCounter {
    ArrayList *counts;
} IntCounter;

IntCounter new_intcounter(void);
void free_intcounter(IntCounter *counter);
void intcounter_insert(IntCounter *counter, int n);

int intcounter_get(IntCounter *ctr, int value);
int intcounter_kth_largest(IntCounter *counter, size_t k);
int intcounter_kth_smallest(IntCounter *counter, size_t k);

#endif
