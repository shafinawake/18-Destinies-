#include "engine/framebuffer.h"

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
