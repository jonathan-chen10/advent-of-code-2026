#include "solution.h"

Solver solver_for(int day) {
    Solver daySolvers[12] = {
        Day1Solver,
        Day2Solver,
        Day3Solver,
        Day4Solver,
        Day5Solver,
        Day6Solver,
        Day7Solver,
        Day8Solver,
        Day9Solver,
        Day10Solver,
        Day11Solver,
        Day12Solver,
    };

    return daySolvers[day - 1];
}
