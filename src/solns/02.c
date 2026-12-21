#include <stdio.h>

#include "parsing.h"
#include "solution.h"

static int map_color(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

static int solve_a(FILE *file)
{
    char *program = readline_str(file);
    char current_color = 'r';
    int sum = 0;
    for (size_t i = 0; program[i] != '\0' && map_color(program[i]) != -1; ++i) {
        int offset = (map_color(program[i]) - map_color(current_color)) % 6;
        if (offset <= 0) offset += 6;
        sum += offset;
        current_color = program[i];
    }
    return sum;
}

static int solve_b(FILE *file)
{
    (void)file;
    fputs("No solution for part B implemented.\n", stderr);
    return 0;
}

Solver Day2Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

