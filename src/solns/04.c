#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parsing.h"
#include "solution.h"

bool refine_barcode_candidate(char *pattern, size_t patternLength, char *nextSeq, size_t seqLength)
{
    assert(seqLength <= patternLength);
    for (size_t i = 0; i < seqLength; ++i)
    {
        if (pattern[i] == '?')
            pattern[i] = nextSeq[i];
        else if (nextSeq[i] != '?' && pattern[i] != nextSeq[i])
            return false;
    }
    return true;
}

static int solve_a(FILE *file)
{
    long sum = 0;
    while (1)
    {
        const char *barcode = readline_str(file);
        if (barcode == NULL)
            break;
        size_t barcodeLength = strlen(barcode) - 1; // The last character is a newline, not a null terminator
        for (size_t candidate_length = 1; candidate_length <= barcodeLength; ++candidate_length)
        {
            char guess[candidate_length];
            strncpy(guess, barcode, candidate_length);

            bool sat = true;
            for (size_t offset = 0; offset < barcodeLength; offset += candidate_length)
            {
                char nextSegment[candidate_length];
                strncpy(nextSegment, &barcode[offset], candidate_length);
                size_t nextSegmentLength = (barcodeLength - offset) > candidate_length ? candidate_length : (barcodeLength - offset);
                sat = refine_barcode_candidate(guess, candidate_length, nextSegment, nextSegmentLength);
                // printf("Offset: %lu BarcodeLength: %lu\n", offset, barcodeLength);
                // printf("%s vs %s (length %lu): %d\n", guess, nextSegment, nextSegmentLength, sat);
                if (!sat)
                    break;
            }
            if (sat) {
                /*
                printf("Smallest sequence for string %.*s is %.*s of length %lu\n", 
                    (int)barcodeLength, barcode, 
                    (int)candidate_length, guess, 
                    candidate_length
                );
                */
                sum += (long)candidate_length;
                break;
            }
        }
        free((char *)barcode);
    }
    return sum;
}

static int solve_b(FILE *file)
{
    (void)file;
    fputs("No solution for part B implemented.\n", stderr);
    return 0;
}

Solver Day4Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b};
