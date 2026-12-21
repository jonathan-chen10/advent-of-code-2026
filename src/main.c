#include "parsing.h"
#include "solns/solution.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int FILE_PATH_BUF_LENGTH = 64;

int main(int argc, char *argv[]) {
    if (argc == 1) {
        puts("Usage: ./main 1A [test]");
        return 0;
    }
    char *problem = argv[1];
    Solver solver;
    char part;
    int day;
    if (strcmp(problem, "test") == 0) {
        solver = TestSolver;
        part = 'A';
    } else {
        day = atoi(problem);
        solver = solver_for(day);
        part = (strchr(problem, 'B') == NULL) ? 'A' : 'B';
    }

    if (argc > 2 && strcmp(argv[2], "test") == 0) {
        char input_path[FILE_PATH_BUF_LENGTH];
        if (strcmp(problem, "test") == 0) {
            snprintf(input_path, sizeof(input_path), "./data/testdata/inputs/test.txt");
        } else {
            snprintf(input_path, sizeof(input_path), "./data/testdata/inputs/%02d.txt", day);
        }
        char output_path[FILE_PATH_BUF_LENGTH];
        if (strcmp(problem, "test") == 0) {
            snprintf(output_path, sizeof(output_path), "./data/testdata/outputs/test.txt");
        } else {
            snprintf(output_path, sizeof(output_path), "./data/testdata/outputs/%02d%c.txt", day, part);
        }
        
        FILE *input_file = fopen(input_path, "r");
        int actual = (part == 'A') ? solver.solve_a(input_file) : solver.solve_b(input_file);
        if (fclose(input_file) != 0) {
            perror("Failed to close file");
            return 1;
        }
        input_file = NULL;

        FILE *output_file = fopen(output_path, "r");
        int expected = read_single_number(output_file);
        if (fclose(output_file) != 0) {
            perror("Failed to close file");
            return 1;
        }
        output_file = NULL;

        if (expected == actual) {
            printf("SUCCESS! Actual result matches expected result %d.\n", expected);
        } else {
            printf("FAILED!\nExpected result: %d\n  Actual result %d\n", expected, actual);
        }
    } else {
        char input_path[FILE_PATH_BUF_LENGTH];
        if (strcmp(problem, "test") == 0) {
            snprintf(input_path, sizeof(input_path), "./data/inputs/test.txt");
        } else {
            snprintf(input_path, sizeof(input_path), "./data/inputs/%02d.txt", day);
        }
        
        FILE *input_file = fopen(input_path, "r");
        int result = (part == 'A') ? solver.solve_a(input_file) : solver.solve_b(input_file);
        if (fclose(input_file) != 0) {
            perror("Failed to close file");
            return 1;
        }
        input_file = NULL;

        printf("%d\n", result);
    }
    return 0;
}
