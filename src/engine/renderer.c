#include "engine/renderer.h"
#include <stdio.h>

static const char *color_to_ansi(ColorId c) {
    switch (c) {
        case COL_WHITE:   return "\033[1;37m";
        case COL_CYAN:    return "\033[1;36m";
        case COL_YELLOW:  return "\033[1;33m";
        case COL_GREEN:   return "\033[1;32m";
        case COL_RED:     return "\033[1;31m";
        case COL_MAGENTA: return "\033[1;35m";
        case COL_BLUE:    return "\033[1;34m";
        case COL_DIM:     return "\033[2;37m";
        default:          return "\033[0m";
    }
}

void render_clear_screen(const EngineConfig *cfg) {
    if (cfg->ansi_color) {
        printf("\033[2J\033[H");
    } else {
        printf("\n\n");
    }
}

void render_present(const Framebuffer *fb, const EngineConfig *cfg) {
    ColorId last = COL_RESET;
    for (i32 y = 0; y < fb->height; ++y) {
        for (i32 x = 0; x < fb->width; ++x) {
            FBCell cell = fb->cells[y][x];
            if (cfg->ansi_color && cell.color != last) {
                printf("%s", color_to_ansi(cell.color));
                last = cell.color;
            }
            putchar(cell.ch);
        }
        putchar('\n');
    }
    if (cfg->ansi_color) printf("\033[0m");
    fflush(stdout);
}

void render_divider(const EngineConfig *cfg, ColorId color) {
    if (cfg->ansi_color) printf("%s", color_to_ansi(color));
    for (i32 i = 0; i < cfg->screen_width; ++i) putchar('=');
    if (cfg->ansi_color) printf("\033[0m");
    putchar('\n');
}

void render_hud(const GameState *state, const EngineConfig *cfg) {
    if (cfg->ansi_color) printf("\033[1;33m");
    printf("[PLAYER: %-12s | LVL: %d/4 | PUZZLES: %d/8 | HINTS: %d | CODES: %u,%u,%u,%u]\n",
           state->player_name, state->current_level,
           state->puzzles_cleared, state->hints_used,
           (unsigned)state->chosen[0], (unsigned)state->chosen[1],
           (unsigned)state->chosen[2], (unsigned)state->chosen[3]);
    if (cfg->ansi_color) printf("\033[0m");
}

