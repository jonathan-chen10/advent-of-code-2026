#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_structures/stringbuffer.h"
#include "parsing.h"
#include "solution.h"

static bool refine_barcode_candidate(char *pattern, size_t patternLength, char *nextSeq, size_t seqLength)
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

static size_t shortest_barcode_length(const char *barcode) {
    size_t barcodeLength = strlen(barcode);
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
            return candidate_length;
        }
    }
    fprintf(stderr, 
        "No successful sequence found for barcode %.*s of length %lu\n", 
        (int)barcodeLength, barcode, barcodeLength
    );
   return 0;
}

static int solve_a(FILE *file)
{
    long sum = 0;
    while (1)
    {
        const char *barcode = readline_str(file);
        if (barcode == NULL)
            break;
        sum += shortest_barcode_length(barcode);
        free((char *)barcode);
    }
    return sum;
}

static int solve_b(FILE *file)
{
    StringBuffer buf = new_stringbuffer(32);
    while (1)
    {
        const char *barcode = readline_str(file);
        if (barcode == NULL)
            break;
        stringbuffer_append(&buf, barcode);
        free((char *)barcode);
    }
    //printf("%s\n", buf.data);
    size_t result = shortest_barcode_length(buf.data);
    free(buf.data);
    return result;
}

Solver Day4Solver = {
    .solve_a = solve_a,
    .solve_b = solve_b};
