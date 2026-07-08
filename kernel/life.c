#include "life.h"
#include <stddef.h>

int cell_lives(const int submatrix[3][3], const int rule[RULE_SIZE]) {
    int cell = submatrix[1][1];
    int live_cells = 0;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (col == 1 && row == 1)
                continue;

            live_cells += (submatrix[row][col] > 0); // alive = any age > 0
        }
    }

    int was_alive = cell > 0;

    if (was_alive && live_cells >= rule[1] && live_cells <= rule[0])
        return cell + 1; // survives, gets older

    if (!was_alive && live_cells == rule[2])
        return 1; // born, age 1

    return 0; // dies
}

int count_alive(const int world[][MAX_COLS], int rows_count, int cols_count) {
    int alive = 0;

    for (size_t row = 1; row < rows_count + 1; row++) {
        for (size_t col = 1; col < cols_count + 1; col++) {
            alive += (get_cell(world, row, col) > 0);
        }
    }

    return alive;
}

int age_to_color(int age) {
    if (age <= 0)
        return 0;

    int age_capped = age > MAX_AGE ? MAX_AGE : age;

    return age_capped + 1;
}

void clear_world(int world[][MAX_COLS], int rows_count, int cols_count) {
    if (cols_count > VIRTUAL_MAX_COLS || rows_count < 2 || cols_count < 2)
        return;

    for (size_t row = 1; row < rows_count + 1; row++) {
        for (size_t col = 1; col < cols_count + 1; col++) {
            world[row][col] = 0;
        }
    }
}

void set_cell(int world[][MAX_COLS], int row, int col, int value) {
    world[row][col] = value;
}

int get_cell(const int world[][MAX_COLS], int row, int col) {
    return world[row][col];
}

void copy_world(int world1[][MAX_COLS], int rows_count, int world2[][MAX_COLS]) {
    for (int row = 0; row < rows_count + 2; row++) {
        for (int col = 0; col < MAX_COLS; col++) {
            world1[row][col] = world2[row][col];
        }
    }
}

void update_world(
    int world[][MAX_COLS],
    int rows_count, int cols_count,
    int world_aux[][MAX_COLS], const int rule[RULE_SIZE]) {
    for (size_t row = 1; row < rows_count + 1; row++) {
        for (size_t col = 1; col < cols_count + 1; col++) {
            int pre_row = row - 1;
            if (pre_row == 0)
                pre_row = rows_count;

            int pos_row = row + 1;
            if (pos_row == rows_count + 1)
                pos_row = 1;

            int pre_col = col - 1;
            if (pre_col == 0)
                pre_col = cols_count;

            int pos_col = col + 1;
            if (pos_col == cols_count + 1)
                pos_col = 1;

            int submatrix[3][3];
            submatrix[0][0] = get_cell(world, pre_row, pre_col);
            submatrix[0][1] = get_cell(world, pre_row, col);
            submatrix[0][2] = get_cell(world, pre_row, pos_col);
            submatrix[1][0] = get_cell(world, row, pre_col);
            submatrix[1][1] = get_cell(world, row, col);
            submatrix[1][2] = get_cell(world, row, pos_col);
            submatrix[2][0] = get_cell(world, pos_row, pre_col);
            submatrix[2][1] = get_cell(world, pos_row, col);
            submatrix[2][2] = get_cell(world, pos_row, pos_col);

            set_cell(world_aux, row, col, cell_lives(submatrix, rule));
        }
    }

    copy_world(world, rows_count, world_aux);
}

void display_world(u8 *vga, const int world[][MAX_COLS], int rows_count, int cols_count) {
    int cell_size = 2;

    for (size_t row = 1; row < rows_count + 1; row++) {
        for (size_t col = 1; col < cols_count + 1; col++) {
            int color = age_to_color(get_cell(world, row, col));

            int x_start = (col - 1) * cell_size;
            int y_start = (row - 1) * cell_size;

            for (int y = 0; y < cell_size; y++) {
                for (int x = 0; x < cell_size; x++) {
                    int px = x_start + x;
                    int py = y_start + y;
                    vga[py * VGA_WIDTH + px] = color;
                }
            }
        }
    }
}