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
    for (size_t i = 0; i < grid.length; ++i) {
        free(*((ArrayList **)(grid.data))[i]->data);
        free(((ArrayList **)(grid.data))[i]->data);
    }
    free_arraylist_and_data(&grid);
    return count;
    return count;
}

static int solve_b(FILE *file)
{
    ArrayList grid = readchars2D(file);
    int count = 0;
    size_t height = grid.length;
    size_t width = ((ArrayList **)(grid.data))[0]->length;
    for (size_t rowIdx = 0; rowIdx < height; ++rowIdx) {
        for (size_t colIdx = 0; colIdx < width; ++colIdx) {
            char value = *(char *)((ArrayList *)grid.data[rowIdx])->data[colIdx];
            if (value == '#') {
                for (size_t rowOffset = 0; rowOffset < height - rowIdx; ++rowOffset) {
                    for (size_t colOffset = 1; colOffset < width - colIdx; ++colOffset) {
                        if (
                            rowIdx + rowOffset + colOffset >= height || 
                            colIdx + colOffset  >= width || 
                            (int)colIdx - (int)rowOffset < 0
                        ) continue;
                        char cmpValue1 = *(char *)((ArrayList *)grid.data[rowIdx + rowOffset])->data[colIdx + colOffset];
                        char cmpValue2 = *(char *)((ArrayList *)grid.data[rowIdx + colOffset])->data[colIdx - rowOffset];
                        char cmpValue3 = *(char *)((ArrayList *)grid.data[rowIdx + rowOffset + colOffset])->data[colIdx + colOffset - rowOffset];
                        if (cmpValue1 == '#' && cmpValue2 == '#' && cmpValue3 == '#') {
                            /*
                            printf(
                                "Square found at (%zu, %zu), (%zu, %zu), (%zu, %zu), (%zu, %zu)\n",
                                rowIdx, colIdx, 
                                rowIdx + rowOffset, colIdx + colOffset,
                                rowIdx + rowOffset + colOffset, colIdx + colOffset - rowOffset,
                                rowIdx + colOffset, colIdx - rowOffset
                            ); 
                            */
                            ++count;
                        }
                    }
                }
            }
        }
    }
    for (size_t i = 0; i < height; ++i) {
        free(*((ArrayList **)(grid.data))[i]->data);
        free(((ArrayList **)(grid.data))[i]->data);
    }
    free_arraylist_and_data(&grid);
    return count;
}

Solver Day3Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b
};

