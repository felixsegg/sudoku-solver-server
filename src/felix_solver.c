//
// Created by Felix on 16.12.2025.
//

#include "felix_solver.h"

#include <stdbool.h>
#include <string.h>
#include <assert.h>

#include "validity_checker.h"


static short get_block_candidate_bitmap(const int array[9][9], const int row, const int col) {
    const int block_mid_row = (row / 3) * 3;
    const int block_mid_col = (col / 3) * 3;

    short bitmap = 0x03FE;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            const int current = array[block_mid_row + i][block_mid_col + j];
            if (current >= 1 && current <= 9)
                bitmap &= ~(1 << current);
        }

    return bitmap;
}

static short get_row_candidate_bitmap(const int array[9][9], const int row) {
    short bitmap = 0x03FE;

    for (int i = 0; i < 9; i++) {
        const int current = array[row][i];
        if (current >= 1 && current <= 9)
            bitmap &= ~(1 << current);
    }

    return bitmap;
}

static short get_col_candidate_bitmap(const int array[9][9], const int col) {
    short bitmap = 0x03FE;

    for (int i = 0; i < 9; i++) {
        const int current = array[i][col];
        if (current >= 1 && current <= 9)
            bitmap &= ~(1 << current);
    }

    return bitmap;
}

static int init_candidates(short candidates[9][9], const int sudoku[9][9]) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            candidates[i][j] = sudoku[i][j]
                                   ? (0x01 << sudoku[i][j])
                                   : get_block_candidate_bitmap(sudoku, i, j)
                                     & get_row_candidate_bitmap(sudoku, i)
                                     & get_col_candidate_bitmap(sudoku, j);

    return 0;
}

/**
 * @brief Returns the position of a set bit on a domain specific bitmap if there is only one bit set.
 *
 * First, the bitmap is masked with 0b 0000 0011 1111 1110 (0x03FE) to get rid of any accidental
 * unwanted information. If only 1 set bit remains, the position of the bit is returned, 0 else.
 *
 * @param bitmap the considered bitmap.
 * @return the position n of a singular set bit (0 < n < 10), 0 else.
 */
static int eval_bitmap_1(const short bitmap) {
    const short masked = bitmap & 0x03FE;

    if (__builtin_popcount(masked) == 1)
        for (int i = 1; i <= 9; i++)
            if ((masked & (1 << i)))
                return i;
    return 0;
}

static void update_peer_bitmaps(short candidates[9][9], int sudoku[9][9], const int row, const int col) {
    int cell_val = sudoku[row][col];

    assert(cell_val >= 1 && cell_val <= 9);

    const int block_base_row = row / 3 * 3;
    const int block_base_col = col / 3 * 3;

    for (int i = 0; i < 9; i++) {
        const int block_row_i = block_base_row + i / 3;
        const int block_col_i = block_base_col + i % 3;

        // Pos not solved yet AND it's not covered by the row or col
        if (!sudoku[block_row_i][block_col_i] && block_row_i != row && block_col_i != col)
            candidates[block_row_i][block_col_i] = candidates[block_row_i][block_col_i] & ~(1 << cell_val);

        // Pos not solved yet AND it's not the cell itself
        if (!sudoku[row][i] && i != col)
            candidates[row][i] = candidates[row][i] & ~(1 << cell_val);

        // Pos not solved yet AND it's not the cell itself
        if (!sudoku[i][col] && i != row)
            candidates[i][col] = candidates[i][col] & ~(1 << cell_val);
    }
}

/**
 * @brief Checks whether only one candidate remains in the given bitmap and if so returns it.
 *
 * @param bitmap the bitmap to be checked
 * @return the value of the remaining candidate, zero else
 */
static int check_pos(const short bitmap) {
    return eval_bitmap_1(bitmap);
}

static int check_peer_bitmaps(const short bitmaps[8]) {
    // logical or over all of them
    short peer_candidates = 0x0000;
    for (int i = 0; i < 8; i++)
        peer_candidates |= bitmaps[i];

    // if all the other ones already ruled out being a specific value, our position has to be that value
    return eval_bitmap_1(~peer_candidates & 0x03FE);
}

static void get_peer_bitmaps_row(const short candidates[9][9], const int row, const int col, short output[8]) {
    int counter = 0;
    for (int i = 0; i < 9; i++)
        if (i != col)
            output[counter++] = candidates[row][i];
}

static int check_row_of(const short candidates[9][9], const int row, const int col) {
    // get all other bitmaps in row
    short bitmaps[8];
    get_peer_bitmaps_row(candidates, row, col, bitmaps);

    return check_peer_bitmaps(bitmaps);
}

static void get_peer_bitmaps_col(const short candidates[9][9], const int row, const int col, short output[8]) {
    int counter = 0;
    for (int i = 0; i < 9; i++)
        if (i != row)
            output[counter++] = candidates[i][col];
}

static int check_col_of(const short candidates[9][9], const int row, const int col) {
    // get all other bitmaps in row
    short bitmaps[8];
    get_peer_bitmaps_col(candidates, row, col, bitmaps);

    return check_peer_bitmaps(bitmaps);
}

static void get_peer_bitmaps_block(const short candidates[9][9], const int row, const int col, short output[8]) {
    // Round them down to get the block base coordinates
    const int block_base_row = row / 3 * 3;
    const int block_base_col = col / 3 * 3;

    int counter = 0;
    for (int i = 0; i < 9; i++) {
        // Get the actual indices for the iteration
        const int row_i = block_base_row + i / 3;
        const int col_i = block_base_col + i % 3;
        // Only consider the block peers of the cell, not the cell itself
        if (row_i != row || col_i != col)
            output[counter++] = candidates[row_i][col_i];
    }
}

static int check_block_of(const short candidates[9][9], const int row, const int col) {
    // get all other bitmaps in row
    short bitmaps[8];
    get_peer_bitmaps_block(candidates, row, col, bitmaps);

    return check_peer_bitmaps(bitmaps);
}

static int do_work(int sudoku[9][9]) {
    short candidates[9][9];
    init_candidates(candidates, sudoku);

    bool changed;
    do {
        changed = false;
        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++) {
                if (sudoku[i][j] != 0)
                    continue;

                // Check if the cell itself has only one possible value left.
                sudoku[i][j] = check_pos(candidates[i][j]);

                // If the simple check didn't work out, check whether it's deductible by the peers in the row, ...
                if (sudoku[i][j] == 0)
                    sudoku[i][j] = check_row_of(candidates, i, j);

                // ... the column, ...
                if (sudoku[i][j] == 0)
                    sudoku[i][j] = check_col_of(candidates, i, j);

                // ... or the block.
                if (sudoku[i][j] == 0)
                    sudoku[i][j] = check_block_of(candidates, i, j);

                // If it wasn't, this cell isn't solvable yet.
                if (sudoku[i][j] == 0)
                    continue;

                // If it was, update all cells possibly affected by this.
                update_peer_bitmaps(candidates, sudoku, i, j);
                changed = true;
            }
    } while (changed);

    return check_game_solved(sudoku);
}

int felix_solve(const int input[9][9], int output[9][9]) {
    memcpy(output, input, sizeof(int) * 9 * 9);

    return do_work(output);
}
