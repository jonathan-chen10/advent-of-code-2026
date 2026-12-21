#include <stdio.h>
#include <stdlib.h>

#include "data_structures/arraylist.h"
#include "parsing.h"
#include "solution.h"

static int solve_a(FILE *file)
{
    ArrayList *nums = readline_ints(file);
    long ans = 0;
    for (size_t i = 0; i < nums->length; ++i)
    {
        ans += *(int *)(nums->data[i]);
    }
    free_arraylist_and_data(nums);
    free(nums);
    return ans;
}

static int solve_b(FILE *_file)
{
    (void)_file;
    fputs("No solution for part B implemented for the test.", stderr);
    return 0;
}

Solver TestSolver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

