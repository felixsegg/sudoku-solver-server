cmake_minimum_required(VERSION 4.0)
project(sudoku_solver_server C)

set(CMAKE_C_STANDARD 11)

add_executable(sudoku_solver_server src/main.c
        src/validity_checker.c
        src/backtracking_solver.c
        src/backtracking_solver.h)
