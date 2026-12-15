#include "game/level3.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include <stdio.h>

void run_level_3(GameState *state, const EngineConfig *cfg) {
    state->current_level = 3;
    render_clear_screen(cfg);
    printf("[LEVEL 3: THE GRAPH CITADEL]\n");
    printf("Suspended towers linked by glowing edges rise above the Abyss.\n\n");

    printf("Q5: Three sky-bridges connect the Outer Vertex. How do you traverse?\n");
    printf("  (a) Breadth-First March  — sweep every neighboring tower level by level.\n");
    printf("  (b) Depth-First Plunge   — sprint down the deepest corridor first.\n");
    printf("  (c) Shortest-Weight Path — follow Dijkstra's golden trail.\n");
    state->q_answers[4] = input_read_abc("  Your choice (a/b/c): ");
}
