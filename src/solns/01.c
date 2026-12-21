#include <stdio.h>

#include "data_structures/arraylist.h"
#include "data_structures/counter.h"
#include "parsing.h"
#include "solution.h"

static int solve_a(FILE *file)
{
    ArrayList nums = arraylist_flatten(readline_ints2D(file));
    IntCounter ctr = new_intcounter();
    for (size_t i = 0; i < nums.length; ++i) {
        intcounter_insert(&ctr, *(int *)nums.data[i]);
    }
    return intcounter_kth_largest(&ctr, 1) * intcounter_kth_largest(&ctr, 2) * intcounter_kth_largest(&ctr, 3);
}

static int solve_b(FILE *file)
{
    (void)file;
    fputs("No solution for part B implemented.\n", stderr);
    return 0;
}

Solver Day1Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

