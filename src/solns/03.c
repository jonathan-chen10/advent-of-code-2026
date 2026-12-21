#include <stdio.h>
#include <stdlib.h>

#include "data_structures/arraylist.h"
#include "parsing.h"
#include "solution.h"

static int solve_a(FILE *file)
{
    ArrayList grid = readchars2D(file);
    int count = 0;
    for (size_t rowIdx = 0; rowIdx < grid.length; ++rowIdx) {
        for (size_t colIdx = 0; colIdx < ((ArrayList **)(grid.data))[0]->length; ++colIdx) {
            char value = *(char *)((ArrayList *)grid.data[rowIdx])->data[colIdx];
            if (value == '#') {
                size_t rowBuffer = grid.length - rowIdx - 1;
                size_t colBuffer = ((ArrayList **)(grid.data))[0]->length - colIdx - 1;
                size_t numToCheck = (rowBuffer > colBuffer) ? colBuffer : rowBuffer;
                for (size_t offset = 1; offset <= numToCheck; ++offset) {
                    char cmpValue1 = *(char *)((ArrayList *)grid.data[rowIdx])->data[colIdx + offset];
                    char cmpValue2 = *(char *)((ArrayList *)grid.data[rowIdx + offset])->data[colIdx];
                    char cmpValue3 = *(char *)((ArrayList *)grid.data[rowIdx + offset])->data[colIdx + offset];
                    if (cmpValue1 == '#' && cmpValue2 == '#' && cmpValue3 == '#') ++count;
                }
            }
        }
    }
    free(((ArrayList **)(grid.data))[0]->data);
    free_arraylist_and_data(&grid);
    return count;
}

static int solve_b(FILE *file)
{
    (void)file;
    fputs("No solution for part B implemented.\n", stderr);
    return 0;
}

Solver Day3Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

