#include "engine/framebuffer.h"
#include <string.h>

void fb_init(Framebuffer *fb, i32 w, i32 h) {
    fb->width  = (w > FB_MAX_WIDTH)  ? FB_MAX_WIDTH  : w;
    fb->height = (h > FB_MAX_HEIGHT) ? FB_MAX_HEIGHT : h;
    fb_clear(fb, ' ', COL_WHITE);
}

void fb_clear(Framebuffer *fb, char fill, ColorId color) {
    for (i32 y = 0; y < fb->height; ++y) {
        for (i32 x = 0; x < fb->width; ++x) {
            fb->cells[y][x].ch = fill;
            fb->cells[y][x].color = color;
        }
    }
}

void fb_put_cell(Framebuffer *fb, i32 x, i32 y, char ch, ColorId color) {
    if (x < 0 || y < 0 || x >= fb->width || y >= fb->height) return;
    fb->cells[y][x].ch = ch;
    fb->cells[y][x].color = color;
}

void fb_draw_box(Framebuffer *fb, i32 x, i32 y, i32 w, i32 h, ColorId color) {
    if (w < 2 || h < 2) return;
    fb_put_cell(fb, x, y, '+', color);
    fb_put_cell(fb, x + w - 1, y, '+', color);
    fb_put_cell(fb, x, y + h - 1, '+', color);
    fb_put_cell(fb, x + w - 1, y + h - 1, '+', color);
    for (i32 i = 1; i < w - 1; ++i) {
        fb_put_cell(fb, x + i, y, '-', color);
        fb_put_cell(fb, x + i, y + h - 1, '-', color);
    }
    for (i32 j = 1; j < h - 1; ++j) {
        fb_put_cell(fb, x, y + j, '|', color);
        fb_put_cell(fb, x + w - 1, y + j, '|', color);
    }
}

void fb_draw_text(Framebuffer *fb, i32 x, i32 y, const char *text, ColorId color) {
    if (!text) return;
    i32 len = (i32)strlen(text);
    for (i32 i = 0; i < len; ++i) {
        fb_put_cell(fb, x + i, y, text[i], color);
    }
}

void fb_draw_tilemap(Framebuffer *fb, i32 ox, i32 oy, const char **rows, i32 nrows, ColorId wall_col) {
    for (i32 r = 0; r < nrows; ++r) {
        const char *row = rows[r];
        for (i32 c = 0; row[c] != '\0'; ++c) {
            ColorId col = wall_col;
            if (row[c] == '@') col = COL_YELLOW;
            else if (row[c] == '?') col = COL_GREEN;
            else if (row[c] == '*') col = COL_MAGENTA;
            else if (row[c] == '.') col = COL_DIM;
            fb_put_cell(fb, ox + c, oy + r, row[c], col);
        }
    }
}
