#include "game/level1.h"
#include "engine/framebuffer.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include <stdio.h>

static void draw_level1_scene(const EngineConfig *cfg) {
    Framebuffer fb;
    fb_init(&fb, cfg->screen_width, 11);
    fb_draw_box(&fb, 0, 0, fb.width, fb.height, COL_CYAN);
    fb_draw_text(&fb, 3, 1, "LEVEL 1: THE GATES OF LOGIC [PROPOSITIONAL REALM]", COL_YELLOW);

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
    sprite_blit_gate(&fb, 54, 3);
    render_present(&fb, cfg);
}

static void level1_puzzle1(GameState *state) {
    printf("\n--- PUZZLE 1 (Propositional Logic) ---\n");
    printf("Let P = 1 (True), Q = 0 (False), R = 1 (True).\n");
    printf("Evaluate: ((P -> Q) OR (NOT Q AND R))\n");
    printf("Enter 1 for True or 0 for False (or 'h' for hint):\n");

    bool used_hint = false;
    for (int tries = 0; tries < 2; ++tries) {
        bool hint = false;
        i32 ans = input_read_int("  Answer: ", &hint);

        if (hint) {
            if (!used_hint) {
                state->hints_used++;
                used_hint = true;
            }
            printf("  [Hint] P->Q is 0, while NOT Q is 1 and (1 AND 1) = 1.\n");
            tries--;
            continue;
        }

        if (ans == 1) {
            printf("  [OK] Logic Lock clicks open!\n");
            state->puzzle_solved[0] = true;
            state->puzzles_cleared++;
            return;
        }

        printf("  [X] Incorrect. Try one more time.\n");
    }
    printf("  [!] Lock bypassed with penalty (correct value: 1).\n");
}

static void level1_puzzle2(GameState *state) {
    printf("\n--- PUZZLE 2 (De Morgan's Law & Truth Rows) ---\n");
    printf("By De Morgan's Law, NOT(A OR B) is equivalent to (NOT A AND NOT B).\n");
    printf("Across all 4 rows of (A,B), how many rows make NOT(A OR B) TRUE?\n");

    bool used_hint = false;
    for (int tries = 0; tries < 2; ++tries) {
        bool hint = false;
        i32 ans = input_read_int("  Answer (0-4, or 'h'): ", &hint);

        if (hint) {
            if (!used_hint) {
                state->hints_used++;
                used_hint = true;
            }
            printf("  [Hint] Only when BOTH A=0 and B=0 is (NOT A AND NOT B) true.\n");
            tries--;
            continue;
        }

        if (ans == 1) {
            printf("  [OK] De Morgan's Gate swings wide!\n");
            state->puzzle_solved[1] = true;
            state->puzzles_cleared++;
            return;
        }

        printf("  [X] Not quite. Try again.\n");
    }

    printf("  [!] Gate forced open (correct answer: 1).\n");
}

void run_level_1(GameState *state, const EngineConfig *cfg) {
    state->current_level = 1;
    render_clear_screen(cfg);
    draw_level1_scene(cfg);

    printf("You stand before the twin Boolean Pillars guarding the Citadel.\n\n");

    printf("Q1: Three inscribed archways glow ahead. Which path do you take?\n");
    printf("  (a) The Conjunction Arch: steady, requiring every seal to hold true.\n");
    printf("  (b) The Disjunction Arch: bold, opening if even one torch burns.\n");
    printf("  (c) The Implication Arch: cunning, trading premise for consequence.\n");

    state->q_answers[0] = input_read_abc("  Your choice (a/b/c): ");
    level1_puzzle1(state);

    printf("\nQ2: A Sentinel asks what tool you carry into the inner hall:\n");
    printf("  (a) The Truth Lantern: reveals hidden contradictions.\n");
    printf("  (b) The Axiomatic Blade: cuts away redundant premises.\n");
    printf("  (c) The Mirror of Duals: flips AND into OR at will.\n");

    state->q_answers[1] = input_read_abc("  Your choice (a/b/c): ");
    state->chosen[0] = encode_choice_pair(state->q_answers[0], state->q_answers[1]);
    level1_puzzle2(state);

    printf("\n>> Level 1 Complete! chosen1 = (%c & %c) -> code %u\n",
           state->q_answers[0], state->q_answers[1], (unsigned)state->chosen[0]);
}
