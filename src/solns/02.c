#include <stdio.h>

#include "data_structures/counter.h"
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
    char *program = readline_str(file);
    // We'll reuse this lol
    IntCounter ctr = new_intcounter();
    for (size_t i = 0; program[i] != '\0' && map_color(program[i]) != -1; ++i) {
        intcounter_insert(&ctr, (int)program[i]);
    }
    const char best_order[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
    char current_color = 'r';
    int sum = 0;
    for (size_t i = 0; i < 6; ++i) {
        // find the distance to the first one
        int num_entries = intcounter_get(&ctr, (int)best_order[i]);
        if (num_entries > 0) {
            int offset = (map_color(best_order[i]) - map_color(current_color)) % 6;
            if (offset <= 0) offset += 6;
            sum += offset + (num_entries - 1) * 6;
            current_color = best_order[i];
        }
    }
    free_intcounter(&ctr);
    return sum;
}

Solver Day2Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

