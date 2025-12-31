//
// Created by Felix on 30.12.2025.
//

#include "backtracking_solver.h"

#include <string.h>

#include "validity_checker.h"

static Validity solve_next(int sudoku[9][9], const int pos) {
    if (pos > 80)
        return VALID;

    // Calculate the actual 2D coordinate from the flattened coordinate
    const int row = pos / 9;
    const int col = pos % 9;

    if (sudoku[row][col] == 0)
        for (int i = 1; i <= 9; i++) {
            sudoku[row][col] = i;
            switch (check_local_validity(sudoku, row, col)) {
                case VALID:
                    switch (solve_next(sudoku, pos + 1)) {
                        case VALID:
                            return VALID;
                        case INVALID:
                            if (i < 9)
                                continue;
                            sudoku[row][col] = 0;
                            return INVALID;
                        case ERROR:
                            return ERROR;
                    }
                    break;
                case INVALID:
                    if (i < 9)
                        continue;
                    sudoku[row][col] = 0;
                    return INVALID;
                case ERROR:
                    return ERROR;
            }
        }
    else if (sudoku[row][col] >= 1 && sudoku[row][col] <= 9)
        switch (check_local_validity(sudoku, row, col)) {
            case VALID:
                return solve_next(sudoku, pos + 1);
            case INVALID:
                return INVALID;
            case ERROR:
                return ERROR;
        }
    return ERROR;
}

int backtracking_solve(const int input[9][9], int output[9][9]) {
    memcpy(output, input, sizeof(int) * 9 * 9);
    return solve_next(output, 0);
}
