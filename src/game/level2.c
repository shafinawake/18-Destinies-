#include "game/level2.h"
#include "engine/input.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_2(GameState *state, const EngineConfig *cfg) {
    state->current_level = 2;  /* start level 2 */
    render_clear_screen(cfg);
    
    printf("[LEVEL 2: THE SET-THEORY LABYRINTH]\n");
    printf("Overlapping crystalline rings form a maze of subsets and intersections.\n");
    

    printf("Q3: Three shifting corridors surround the Venn Fountain. Which do you enter?\n");
    printf(" (a) The Union Corridor:  gathers every clue from all halls.\n");
    printf("  (b) The Intersection Vault:  narrow, keeping only shared truths.\n");
    printf("  (c) The Complement Passage:  walks through everything left unseen.\n");
    state->q_answers[2] = input_read_abc(" Your choice (a/b/c): ");
    

    printf("Q3: Three shifting corridors surround the Venn Fountain. Which do you enter?\n");
    printf("  (a) The Union Corridor:  gathers every clue from all halls.\n");
    printf("  (b) The Intersection Vault:  narrow, keeping only shared truths.\n");
    printf("  (c) The Complement Passage:  walks through everything left unseen.\n");
    
    state->q_answers[2] = input_read_abc("  Your choice (a/b/c): ");
}
