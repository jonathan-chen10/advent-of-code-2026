#include <stdio.h>
#include <stdlib.h>

#include "data_structures/arraylist.h"
#include "data_structures/counter.h"
#include "parsing.h"
#include "solution.h"

static int solve_a(FILE *file)
{
    ArrayList nums2D = readline_ints2D(file);
    ArrayList nums = arraylist_flatten(nums2D);
    for (size_t i = 0; i < nums2D.length; ++i) {
        free_arraylist(nums2D.data[i]);
        free(nums2D.data[i]);
    }
    free_arraylist(&nums2D);
    IntCounter ctr = new_intcounter();
    for (size_t i = 0; i < nums.length; ++i) {
        intcounter_insert(&ctr, *(int *)nums.data[i]);
    }
    int result = intcounter_kth_largest(&ctr, 1) * intcounter_kth_largest(&ctr, 2) * intcounter_kth_largest(&ctr, 3);
    free_intcounter(&ctr);
    free_arraylist_and_data(&nums);
    return result;
}

static int solve_b(FILE *file)
{
    ArrayList nums2D = readline_ints2D(file);
    ArrayList nums = arraylist_flatten(nums2D);
    for (size_t i = 0; i < nums2D.length; ++i) {
        free_arraylist(nums2D.data[i]);
        free(nums2D.data[i]);
    }
    free_arraylist(&nums2D);
    IntCounter ctr = new_intcounter();
    for (size_t i = 0; i < nums.length; ++i) {
        intcounter_insert(&ctr, *(int *)nums.data[i]);
    }
    int result = intcounter_kth_smallest(&ctr, 1) * intcounter_kth_smallest(&ctr, 2) * intcounter_kth_smallest(&ctr, 3);
    free_intcounter(&ctr);
    free_arraylist_and_data(&nums);
    return result;
}

Solver Day1Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

