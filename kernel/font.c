#include "font.h"
#include <stddef.h>

static const u8 font_0[7] = {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110};
static const u8 font_1[7] = {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110};
static const u8 font_2[7] = {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111};
static const u8 font_3[7] = {0b11111, 0b00010, 0b00100, 0b00010, 0b00001, 0b10001, 0b01110};
static const u8 font_4[7] = {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010};
static const u8 font_5[7] = {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110};
static const u8 font_6[7] = {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110};
static const u8 font_7[7] = {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000};
static const u8 font_8[7] = {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110};
static const u8 font_9[7] = {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100};
static const u8 font_A[7] = {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001};
static const u8 font_G[7] = {0b01110, 0b10001, 0b10000, 0b10111, 0b10001, 0b10001, 0b01110};

const u8 *get_font(char c) {
    switch (c) {
    case '0':
        return font_0;
    case '1':
        return font_1;
    case '2':
        return font_2;
    case '3':
        return font_3;
    case '4':
        return font_4;
    case '5':
        return font_5;
    case '6':
        return font_6;
    case '7':
        return font_7;
    case '8':
        return font_8;
    case '9':
        return font_9;
    case 'A':
        return font_A;
    case 'G':
        return font_G;
    default:
        return NULL;
    }
}

void draw_char(u8 *vga, char c, int x_start, int y_start, int color) {
    const u8 *glyph = get_font(c);
    if (!glyph)
        return;

    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {
            if (glyph[row] & (1 << (4 - col))) {
                vga[(y_start + row) * VGA_WIDTH + (x_start + col)] = color;
            }
        }
    }
}

void draw_string(u8 *vga, const char *str, int x_start, int y_start, int color) {
    int x = x_start;

    while (*str) {
        draw_char(vga, *str, x, y_start, color);
        x += 6; // 5px glyph + 1px spacing
        str++;
    }
}