#ifndef SOLUTION_H
#define SOLUTION_H

#include <stdio.h>

typedef struct Solver
{
    int (*solve_a)(FILE *file);
    int (*solve_b)(FILE *file);
} Solver;

Solver solver_for(int day);

extern Solver TestSolver;
extern Solver Day1Solver;
extern Solver Day2Solver;
extern Solver Day3Solver;
extern Solver Day4Solver;
extern Solver Day5Solver;
extern Solver Day6Solver;
extern Solver Day7Solver;
extern Solver Day8Solver;
extern Solver Day9Solver;
extern Solver Day10Solver;
extern Solver Day11Solver;
extern Solver Day12Solver;

#endif
