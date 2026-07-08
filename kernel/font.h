#pragma once

#include "common.h"

/*
 * Function: get_font
 * ----------------------------
 * Gets the bitmap glyph for a character.
 *
 * c: character to look up (0-9, A, G)
 *
 * returns: pointer to the 7-row bitmap, or NULL if unsupported
 */
const u8 *get_font(char c);

/*
 * Function: draw_char
 * ----------------------------
 * Draws a single character to the VGA framebuffer.
 *
 * vga: pointer to the VGA framebuffer
 * c: character to draw
 * x_start: top-left x pixel position
 * y_start: top-left y pixel position
 * color: VGA palette index to draw with
 */
void draw_char(u8 *vga, char c, int x_start, int y_start, int color);

/*
 * Function: draw_string
 * ----------------------------
 * Draws a null-terminated string to the VGA framebuffer.
 *
 * vga: pointer to the VGA framebuffer
 * str: null-terminated string to draw
 * x_start: top-left x pixel position
 * y_start: top-left y pixel position
 * color: VGA palette index to draw with
 */
void draw_string(u8 *vga, const char *str, int x_start, int y_start, int color);