#pragma once

#include "common.h"

#define RULE_SIZE 3
#define VIRTUAL_MAX_COLS 160
#define MAX_COLS VIRTUAL_MAX_COLS + 2
#define FILE_MAX_LINES 27

// More about game of life: https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life

/*
 * Function: cell_lives
 * ----------------------------
 * Checks if the center cell lives in the next generation:
 *
 * Any live cell with:
 *  - more than "maxNeighbors" neighbors dies -> overpopulation
 *  - fewer than "minNeighbors" neighbors dies -> underpopulation
 *  - otherwise, lives
 *
 * Any dead cell with exactly "neighborsToBorn" neighbors becomes a live cell -> reproduction
 *
 * submatrix: 3x3 matrix of 0s and 1s
 * rule: life game rule -> {maxNeighbors, minNeighbors, neighborsToBorn}
 *
 * returns: 1 (true) if the cell lives in the next generation; otherwise returns 0 (false)
 */
int cell_lives(const int submatrix[3][3], const int rule[RULE_SIZE]);

/*
 * Function: count_alive
 * ----------------------------
 * Counts how many cells are currently alive.
 *
 * world: matrix of 0s and 1s
 * rows_count: number of rows
 * cols_count: number of columns
 *
 * returns: number of alive cells
 */
int count_alive(const int world[][MAX_COLS], int rows_count, int cols_count);

/*
 * Function: age_to_color
 * ----------------------------
 * Maps a cell's age to a VGA palette index, yellow (young) fading to red (old).
 *
 * age: number of generations the cell has been alive (0 = dead)
 *
 * returns: VGA palette index
 */
int age_to_color(int age);

/*
 * Function: clear_world
 * ----------------------------
 * Initializes a world with dead cells and size rows_count x cols_count.
 *
 * world: (rows_count + 2) x (cols_count + 2) matrix of 0s and 1s
 * rows_count: number of rows
 * cols_count: number of columns
 */
void clear_world(int world[][MAX_COLS], int rows_count, int cols_count);

/*
 * Function: set_cell
 * ----------------------------
 * Sets the value to the cell.
 *
 * world: matrix of 0s and 1s
 * row: cell row
 * col: cell column
 * value: value to set
 */
void set_cell(int world[][MAX_COLS], int row, int col, int value);

/*
 * Function: get_cell
 * ----------------------------
 * Gets the cell value.
 *
 * world: matrix of 0s and 1s
 * row: cell row
 * col: cell column
 */
int get_cell(const int world[][MAX_COLS], int row, int col);

/*
 * Function: copy_world
 * ----------------------------
 * Copies world2 into world1 (full MAX_COLS-wide rows, including the
 * boundary padding column, in one memcpy per row).
 *
 * world1: destination matrix
 * rows_count: number of rows
 * world2: source matrix
 */
void copy_world(int world1[][MAX_COLS], int rows_count, int world2[][MAX_COLS]);

/*
 * Function: update_world
 * ----------------------------
 * Updates the world in place.
 *
 * Boundary conditions:
 *  world[i][cols_count + 1]    -> world[i][1]
 *  world[i][0]                 -> world[i][cols_count]
 *  world[rows_count + 1][j]    -> world[1][j]
 *  world[0][j]                 -> world[rows_count][j]
 *
 * world: matrix of 0s and 1s
 * rows_count: number of rows
 * cols_count: number of columns
 * world_aux: scratch buffer used to compute the next generation, then
 *            copied back into world
 * rule: life game rule -> {maxNeighbors, minNeighbors, neighborsToBorn}
 */
void update_world(
    int world[][MAX_COLS], int rows_count, int cols_count,
    int world_aux[][MAX_COLS], const int rule[RULE_SIZE]);

/*
 * Function: display_world
 * ----------------------------
 * Displays the world on a VGA (13h mode) display.
 *
 * - dead cell (0) is represented by ". "
 * - live cell (1) is represented by "X "
 *
 * vga: pointer to the VGA framebuffer
 * world: matrix of 0s and 1s
 * rows_count: number of rows
 * cols_count: number of columns
 */
void display_world(u8 *vga, const int world[][MAX_COLS], int rows_count, int cols_count);