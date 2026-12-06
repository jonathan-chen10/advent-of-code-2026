#include <stdio.h>

#include "solution.h"

static int solve_a(FILE *file)
{
    (void)file;
    fputs("No solution for part A implemented.", stderr);
    return 0;
}

static int solve_b(FILE *file)
{
    (void)file;
    fputs("No solution for part B implemented.", stderr);
    return 0;
}

Solver Day11Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

