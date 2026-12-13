#include "game/level1.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_1(GameState *state, const EngineConfig *cfg) {
    state->current_level = 1;
    render_clear_screen(cfg);
    
    printf("[LEVEL 1: THE GATES OF LOGIC]\n");
    printf("You stand before the twin Boolean Pillars guarding the Citadel.\n\n");

    printf("Q1: Three inscribed archways glow ahead. Which path do you take?\n");
    printf("  (a) The Conjunction Arch:  steady, requiring every seal to hold true.\n");
    printf("  (b) The Disjunction Arch:   bold, opening if even one torch burns.\n");
    printf("  (c) The Implication Arch:   cunning, trading premise for consequence.\n");
    
    state->q_answers[0] = input_read_abc("  Your choice (a/b/c): ");
    
}
