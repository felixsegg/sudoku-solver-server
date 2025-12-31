//
// Created by Felix on 30.12.2025.
//
#ifndef SUDOKU_SOLVER_SERVER_VALIDITY_CHECKER_H
#define SUDOKU_SOLVER_SERVER_VALIDITY_CHECKER_H

#include <stdbool.h>

typedef enum {
    VALID = 0,
    INVALID = 1,
    ERROR = -1
} Validity;

Validity check_block_validity(int input[9][9], int row, int col);

Validity check_row_validity(int input[9][9], int row);

Validity check_col_validity(int input[9][9], int col);

Validity check_validity(int input[9][9]);

Validity check_local_validity(int input[9][9], int row, int col);

bool check_game_solved(int input[9][9]);

#endif //SUDOKU_SOLVER_SERVER_VALIDITY_CHECKER_H
