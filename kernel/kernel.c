#include "common.h"
#include "font.h"
#include "life.h"
#include "prng.h"

u8 *vga = (u8 *)0xA0000; // mode 13h framebuffer, 320x200, 1 byte per pixel = palette index

void outb(u16 port, u8 val) {
    asm volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}

void set_palette_color(u8 index, u8 r, u8 g, u8 b) {
    outb(0x3C8, index);
    outb(0x3C9, r);
    outb(0x3C9, g);
    outb(0x3C9, b);
}

void setup_color_palette(void) {
    // one palette entry per possible age (0..MAX_AGE), same range age_to_color maps into
    for (int i = 0; i <= MAX_AGE; i++) {
        u8 r, g, b;

        // we linearly interpolate R/G/B across three bands
        if (i < 7) {
            // yellow -> orange
            r = 63;
            g = 63 - (i * 20) / 7;
            b = 0;
        } else if (i < 14) {
            // orange -> red
            int j = i - 7;
            r = 63;
            g = 43 - (j * 43) / 7;
            b = 0;
        } else {
            // red -> pink-ish
            int j = i - 14;
            r = 63;
            b = (j * 40) / 6;
        }

        set_palette_color(i + 1, r, g, b);
    }

    set_palette_color(22, 63, 63, 63); // reserve white for text, id 22
}

int itoa(int value, char *buf) {
    int i = 0;

    if (value == 0) {
        buf[i++] = '0';
        buf[i] = '\0';
        return i;
    }

    int start = i;
    while (value > 0) {
        buf[i++] = '0' + (value % 10);
        value /= 10;
    }
    buf[i] = '\0';

    // digits are reversed, flip them
    int end = i - 1;
    while (start < end) {
        char tmp = buf[start];
        buf[start] = buf[end];
        buf[end] = tmp;
        start++;
        end--;
    }

    return i;
}

// Writes "<label><value>" (e.g. "A42") into buf
void labeled_itoa(char label, int value, char *buf) {
    buf[0] = label;
    itoa(value, buf + 1);
}

int kmain(void) {
    setup_color_palette();
    seed_rng(read_rdtsc_low());

    int rows_count = 100;
    int cols_count = 160;

    int rule[RULE_SIZE] = {3, 2, 3}; // {maxNeighbors, minNeighbors, neighborsToBorn}

    static int world[102][MAX_COLS];
    static int world_aux[102][MAX_COLS];

    clear_world(world, rows_count, cols_count);

    int generation = 0;

    while (1) {
        generation++;

        int alive = count_alive(world, rows_count, cols_count);
        int to_spawn = alive < 100 ? 150 : (alive < 500 ? 50 : (alive < 1000 ? 10 : 0));

        // toggle random cells
        for (volatile unsigned int i = 0; i < to_spawn; i++) {
            int row = rand_int(0, rows_count);
            int col = rand_int(0, cols_count);

            set_cell(world, row, col, get_cell(world, row, col) > 0 ? 0 : 1);
        }

        update_world(world, rows_count, cols_count, world_aux, rule);

        // display world and stats
        display_world(vga, world, rows_count, cols_count);

        char alive_str[16];
        char gen_str[16];

        labeled_itoa('A', count_alive(world, rows_count, cols_count), alive_str);
        labeled_itoa('G', generation, gen_str);

        draw_string(vga, alive_str, 10, 10, 22);
        draw_string(vga, gen_str, 10, 20, 22);

        // this is like "wait for the CPU to do N cycles before continuing"
        // so the game speed will depend on the CPU speed
        int wait = 40000000;
        for (volatile unsigned int i = 0; i < wait; i++)
            ;
    }

    return 0;
}