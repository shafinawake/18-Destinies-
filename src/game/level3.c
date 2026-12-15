#include "game/level3.h"
#include "game/puzzle_util.h"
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

    puzzle_run_int(state, 4,
        "PUZZLE 5 (Graph Theory — Handshaking Lemma)",
        "An undirected citadel graph has 6 vertices with degrees {2, 2, 3, 3, 4, 4}.\n"
        "How many total edges |E| does this graph have?",
        "Sum of all vertex degrees equals 2 * |E|. Sum = 18.",
        9);

    printf("\nQ6: The Citadel Keeper asks which graph structure you trust to hold the spire:\n");
    printf("  (a) An Eulerian Circuit    — visits every bridge exactly once.\n");
    printf("  (b) A Minimum Spanning Tree — connects all towers with minimal cost.\n");
    printf("  (c) A Complete Clique K_n  — links every tower directly to all others.\n");
    state->q_answers[5] = input_read_abc("  Your choice (a/b/c): ");
    state->chosen[2] = encode_choice_pair(state->q_answers[4], state->q_answers[5]);

    puzzle_run_int(state, 5,
        "PUZZLE 6 (Trees & Connectivity)",
        "A connected citadel network has 15 watchtowers (vertices) and forms a Tree.\n"
        "Exactly how many bridges (edges) must it contain?",
        "Every tree with n vertices has exactly n - 1 edges.",
        14);
}
