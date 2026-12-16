#include "game/level4.h"
#include "game/puzzle_util.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_4(GameState *state, const EngineConfig *cfg) {
    state->current_level = 4;
    render_clear_screen(cfg);
    printf("[LEVEL 4: THE COMBINATORIAL SANCTUM]\n");
    printf("At the apex of the Citadel lies the XOR Altar of 18 Destinies.\n\n");

    printf("Q7: Three dial mechanisms guard the Sanctum Vault. Which do you turn?\n");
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
}