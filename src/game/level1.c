#include "game/level1.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_1(GameState *state, const EngineConfig *cfg) {
    state->current_level = 1;
    render_clear_screen(cfg);
    
    printf("[LEVEL 1: THE GATES OF LOGIC]\n");
    printf("You stand before the twin Boolean Pillars guarding the Citadel.\n");
    
}
