#include "game/level4.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_4(GameState *state, const EngineConfig *cfg) {
    state->current_level = 4;
    render_clear_screen(cfg);
    printf("[LEVEL 4: THE COMBINATORIAL SANCTUM]\n");
    printf("At the apex of the Citadel lies the XOR Altar of 18 Destinies.\n");
}