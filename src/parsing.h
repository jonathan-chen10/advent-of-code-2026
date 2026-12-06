#ifndef PARSING_H
#define PARSING_H

#include "data_structures/array.h"

#include <stdio.h>

char *readline_str(FILE *file);
ArrayInt readline_ints(FILE *file);

int read_single_number(FILE *file);

#endif
