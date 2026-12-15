#include "game/level3.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_3(GameState *state, const EngineConfig *cfg) {
    state->current_level = 3;
    render_clear_screen(cfg);
    printf("[LEVEL 3: THE GRAPH CITADEL]\n");
    printf("Suspended towers linked by glowing edges rise above the Abyss.\n");
}