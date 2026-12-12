#ifndef ENGINE_FRAMEBUFFER_H
#define ENGINE_FRAMEBUFFER_H

#include "engine/types.h"

typedef struct {
    char ch;
    ColorId color;
} FBCell;

typedef struct {
    i32 width;
    i32 height;
    FBCell cells[FB_MAX_HEIGHT][FB_MAX_WIDTH];
} Framebuffer;

void fb_init(Framebuffer *fb, i32 w, i32 h);
void fb_clear(Framebuffer *fb, char fill, ColorId color);
void fb_put_cell(Framebuffer *fb, i32 x, i32 y, char ch, ColorId color);

void fb_draw_box(Framebuffer *fb, i32 x, i32 y, i32 w, i32 h, ColorId color);
void fb_draw_text(Framebuffer *fb, i32 x, i32 y, const char *text, ColorId color);
void fb_draw_tilemap(Framebuffer *fb, i32 ox, i32 oy, const char **rows, i32 nrows, ColorId wall_col);


#endif
