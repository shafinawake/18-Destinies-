#include "game/level1.h"
#include "game/puzzle_util.h"
#include "engine/framebuffer.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include <stdio.h>

static void draw_level1_scene(const EngineConfig *cfg) {
    Framebuffer fb;
    fb_init(&fb, cfg->screen_width, cfg->screen_height / 2 + 2);
    fb_draw_box(&fb, 0, 0, fb.width, fb.height, COL_CYAN);
    fb_draw_text(&fb, 3, 1, "LEVEL 1: THE GATES OF LOGIC  [PROPOSITIONAL REALM]", COL_YELLOW);
    static const char *map[6] = {
        "########################",
        "#..@....?....#....*....#",
        "#............#.........#",
        "#.....[P->Q]......[!]..#",
        "#......................#",
        "########################"
    };
    fb_draw_tilemap(&fb, 4, 3, map, 6, COL_BLUE);
    sprite_blit_hero(&fb, 34, 4);
    sprite_blit_gate(&fb, 46, 3);
    sprite_blit_level_emblem(&fb, 1, 63, 4);
    render_present(&fb, cfg);
}

void run_level_1(GameState *state, const EngineConfig *cfg) {
    state->current_level = 1;
    render_clear_screen(cfg);
    draw_level1_scene(cfg);

    printf("\nQ1: Three inscribed archways glow ahead. Which path do you take?\n");
    printf("  (a) The Conjunction Arch:  steady, requiring every seal to hold true.\n");
    printf("  (b) The Disjunction Arch:  bold, opening if even one torch burns.\n");
    printf("  (c) The Implication Arch:  cunning, trading premise for consequence.\n");
    state->q_answers[0] = input_read_abc("  Your choice (a/b/c): ");

    puzzle_run_int(state, 0,
        "PUZZLE 1 (Propositional Logic)",
        "Let P = 1 (True), Q = 0 (False), R = 1 (True).\n"
        "Evaluate: ((P -> Q) OR (NOT Q AND R))  [Enter 1=True, 0=False]",
        "P->Q is 0, while NOT Q is 1 and (1 AND 1) = 1.",
        1);

    printf("\nQ2: A Sentinel asks what tool you carry into the inner hall:\n");
    printf("  (a) The Truth Lantern:  reveals hidden contradictions.\n");
    printf("  (b) The Axiomatic Blade:  cuts away redundant premises.\n");
    printf("  (c) The Mirror of Duals:  flips AND into OR at will.\n");
    state->q_answers[1] = input_read_abc("  Your choice (a/b/c): ");
    state->chosen[0] = encode_choice_pair(state->q_answers[0], state->q_answers[1]);

    puzzle_run_int(state, 1,
        "PUZZLE 2 (De Morgan's Law & Truth Rows)",
        "By De Morgan's Law, NOT(A OR B) == (NOT A AND NOT B).\n"
        "Across all 4 rows of (A,B), how many rows make NOT(A OR B) TRUE?",
        "Only when BOTH A=0 and B=0 is (NOT A AND NOT B) true.",
        1);

    
    printf("\n>> Level 1 Complete! chosen1 = (%c & %c) -> code %u\n",
           state->q_answers[0], state->q_answers[1], (unsigned)state->chosen[0]);
}
