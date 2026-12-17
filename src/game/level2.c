#include "game/level2.h"
#include "game/puzzle_util.h"
#include "engine/framebuffer.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include <stdio.h>

static void draw_level2_scene(const EngineConfig *cfg) {
    Framebuffer fb;
    fb_init(&fb, cfg->screen_width, cfg->screen_height / 2 + 2);
    fb_draw_box(&fb, 0, 0, fb.width, fb.height, COL_GREEN);
    fb_draw_text(&fb, 3, 1, "LEVEL 2: THE SET-THEORY LABYRINTH  [VENN REALM]", COL_YELLOW);
    static const char *venn[6] = {
        "   .-----.   .-----.   ",
        "  /   A   \\ /   B   \\  ",
        " |   12  ( 6 )   8   | ",
        "  \\       / \\       /  ",
        "   '-----'   '-----'   ",
        "    |A U B| = ?        "
    };
    fb_draw_tilemap(&fb, 4, 3, venn, 6, COL_CYAN);
    sprite_blit_hero(&fb, 36, 4);
    fb_draw_text(&fb, 44, 4, "|P(S)| = 2^|S|", COL_MAGENTA);
    sprite_blit_level_emblem(&fb, 2, 63, 4);
    render_present(&fb, cfg);
}

void run_level_2(GameState *state, const EngineConfig *cfg) {
    state->current_level = 2;
    render_clear_screen(cfg);
    draw_level2_scene(cfg);

    printf("\nQ3: Three shifting corridors surround the Venn Fountain. Which do you enter?\n");
    printf("  (a) The Union Corridor        — gathers every clue from all halls.\n");
    printf("  (b) The Intersection Vault    — narrow, keeping only shared truths.\n");
    printf("  (c) The Complement Passage    — walks through everything left unseen.\n");
    state->q_answers[2] = input_read_abc("  Your choice (a/b/c): ");

    puzzle_run_int(state, 2,
        "PUZZLE 3 (Inclusion-Exclusion Principle)",
        "In a guild of scholars: |A| = 18 know Logic, |B| = 14 know Graphs,\n"
        "and |A n B| = 6 know both. What is |A U B|?",
        "|A U B| = |A| + |B| - |A n B| = 18 + 14 - 6.",
        26);

    printf("\nQ4: A Pedestal offers one Set Relic for the Citadel ahead:\n");
    printf("  (a) The Power-Set Prism  — multiplies possibilities by 2^n.\n");
    printf("  (b) The Bijection Key    — maps every lock one-to-one.\n");
    printf("  (c) The Empty-Set Cloak  — renders you invisible to guards.\n");
    state->q_answers[3] = input_read_abc("  Your choice (a/b/c): ");
    state->chosen[1] = encode_choice_pair(state->q_answers[2], state->q_answers[3]);

    puzzle_run_int(state, 3,
        "PUZZLE 4 (Power Set Cardinality)",
        "A mystic rune set S = {alpha, beta, gamma, delta, epsilon} has |S| = 5.\n"
        "How many total subsets are in the power set P(S)?",
        "A set of size n has |P(S)| = 2^n subsets.",
        32);

    printf("\n>> Level 2 Complete! chosen2 = (%c & %c) -> code %u\n",
           state->q_answers[2], state->q_answers[3], (unsigned)state->chosen[1]);
}
