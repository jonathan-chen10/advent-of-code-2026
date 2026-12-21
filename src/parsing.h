#ifndef PARSING_H
#define PARSING_H

#include "data_structures/arraylist.h"

#include <stdio.h>

char *readline_str(FILE *file);
ArrayList *readline_ints(FILE *file);
ArrayList readline_ints2D(FILE *file);
ArrayList readchars2D(FILE *file);

int read_single_number(FILE *file);

#endif
