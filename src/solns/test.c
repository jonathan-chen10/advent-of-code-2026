#include <stdio.h>
#include <stdlib.h>

#include "data_structures/array.h"
#include "parsing.h"
#include "solution.h"

static int solve_a(FILE *file)
{
    ArrayInt nums = readline_ints(file);
    long ans = 0;
    for (size_t i = 0; i < nums.length; ++i)
    {
        ans += nums.data[i];
    }
    free(nums.data);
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

