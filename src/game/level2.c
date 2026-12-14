#include "game/level2.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_2(GameState *state, const EngineConfig *cfg) {
    state->current_level = 2;  /* start level 2 */
    render_clear_screen(cfg);
    
    printf("[LEVEL 2: THE SET-THEORY LABYRINTH]\n");
    printf("Overlapping crystalline rings form a maze of subsets and intersections.\n");
    
}
