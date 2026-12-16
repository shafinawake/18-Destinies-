#include "game/level4.h"
#include "game/puzzle_util.h"
#include "engine/framebuffer.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include <stdio.h>

static void draw_level4_scene(const EngineConfig *cfg) {
    Framebuffer fb;
    fb_init(&fb, cfg->screen_width, 11);
    fb_draw_box(&fb, 0, 0, fb.width, fb.height, COL_YELLOW);
    fb_draw_text(&fb, 3, 1, "LEVEL 4: THE COMBINATORIAL SANCTUM  [XOR ALTAR]", COL_YELLOW);
    static const char *altar[6] = {
        "      /===========\\      ",
        "     |  (c1 ^ c2)  |     ",
        "     |  ^ c3 ^ c4  |     ",
        "    /|=============|\\    ",
        "   /_|  1 ... 18   |_\\   ",
        "  ====================   "
    };
    fb_draw_tilemap(&fb, 4, 3, altar, 6, COL_MAGENTA);
    sprite_blit_hero(&fb, 38, 4);
    fb_draw_text(&fb, 50, 4, "C(n,k) = n!/k!(n-k)!", COL_CYAN);
    fb_draw_text(&fb, 50, 6, "FINAL DESTINY GATE", COL_GREEN);
    render_present(&fb, cfg);
}

void run_level_4(GameState *state, const EngineConfig *cfg) {
    state->current_level = 4;
    render_clear_screen(cfg);
    draw_level4_scene(cfg);

    printf("\nQ7: Three dial mechanisms guard the Sanctum Vault. Which do you turn?\n");
    printf("  (a) The Permutation Wheel — order matters above all else.\n");
    printf("  (b) The Combination Dial  — only the chosen subset matters.\n");
    printf("  (c) The Recurrence Pendulum — builds tomorrow from yesterday.\n");
    state->q_answers[6] = input_read_abc("  Your choice (a/b/c): ");

    puzzle_run_int(state, 6,
        "PUZZLE 7 (Pigeonhole Principle)",
        "A chest holds gems of 7 distinct colors in total darkness.\n"
        "What is the MINIMUM number of gems you must draw to guarantee\n"
        "at least 2 gems of the SAME color?",
        "With k = 7 colors (pigeonholes), you need k + 1 draws to guarantee a match.",
        8);

    printf("\nQ8: Before the XOR Altar awakens, declare your final oath:\n");
    printf("  (a) Preserve the Axioms   — keep the Citadel's order eternal.\n");
    printf("  (b) Rewrite the Calculus  — forge a brand-new logic for the realm.\n");
    printf("  (c) Shatter the Paradox   — free every mind from fixed rules.\n");
    state->q_answers[7] = input_read_abc("  Your choice (a/b/c): ");
    state->chosen[3] = encode_choice_pair(state->q_answers[6], state->q_answers[7]);

    puzzle_run_int(state, 7,
        "PUZZLE 8 (Combinatorics — Binomial Coefficient)",
        "From 6 ancient runes, you must select an unordered team of 3 runes.\n"
        "Compute C(6, 3) = 6! / (3! * 3!).",
        "(6 * 5 * 4) / (3 * 2 * 1) = 120 / 6.",
        20);
    printf("\n>> Level 4 Complete! chosen4 = (%c & %c) -> code %u\n",
           state->q_answers[6], state->q_answers[7], (unsigned)state->chosen[3]);
}