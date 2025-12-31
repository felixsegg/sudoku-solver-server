//
// Created by Felix on 16.12.2025.
//

#include "validity_checker.h"

Validity check_block_validity(int input[9][9], const int row, const int col) {
    const int block_mid_row = (row / 3) * 3;
    const int block_mid_col = (col / 3) * 3;

    unsigned int bitmap = 0x00;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            const int current = input[block_mid_row + i][block_mid_col + j];
            if (current < 0 || current > 9)
                return ERROR;
            if (current == 0)
                continue;
            if (bitmap & 1 << current)
                return INVALID;
            bitmap |= 1 << current;
        }
    }
    return VALID;
}

Validity check_row_validity(int input[9][9], const int row) {
    unsigned int bitmap = 0x00;
    for (int i = 0; i < 9; i++) {
        const int current = input[row][i];
        if (current < 0 || current > 9)
            return ERROR;
        if (current == 0)
            continue;
        if (bitmap & 1 << current)
            return INVALID;
        bitmap |= 1 << current;
    }
    return VALID;
}

Validity check_col_validity(int input[9][9], const int col) {
    unsigned int bitmap = 0x00;
    for (int i = 0; i < 9; i++) {
        const int current = input[i][col];
        if (current < 0 || current > 9)
            return ERROR;
        if (current == 0)
            continue;
        if (bitmap & 1 << current)
            return INVALID;
        bitmap |= 1 << current;
    }
    return VALID;
}

Validity check_validity(int input[9][9]) {
    for (int i = 0; i < 9; i++) {
        const int row_validity = check_row_validity(input, i);
        const int col_validity = check_col_validity(input, i);
        const int block_validity = check_block_validity(input, (i / 3) * 3, (i % 3) * 3);
        if (row_validity == ERROR || col_validity == ERROR || block_validity == ERROR)
            return ERROR;
        if (row_validity == INVALID || col_validity == INVALID || block_validity == INVALID)
            return INVALID;
    }
    return VALID;
}

Validity check_local_validity(int input[9][9], const int row, const int col) {
    const int row_validity = check_row_validity(input, row);
    const int col_validity = check_col_validity(input, col);
    const int block_validity = check_block_validity(input, row, col);
    if (row_validity == ERROR || col_validity == ERROR || block_validity == ERROR)
        return ERROR;
    if (row_validity == INVALID || col_validity == INVALID || block_validity == INVALID)
        return INVALID;

    return VALID;
}

bool check_game_solved(int input[9][9]) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            if (input[i][j] < 1 || input[i][j] > 9)
                return false;

    return check_validity(input) == VALID;
}
