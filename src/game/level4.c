#include "game/level4.h"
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
}