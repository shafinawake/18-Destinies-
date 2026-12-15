#include "game/level3.h"
#include "game/puzzle_util.h"
#include "engine/framebuffer.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include <stdio.h>

static void draw_level3_scene(const EngineConfig *cfg) {
    Framebuffer fb;
    fb_init(&fb, cfg->screen_width, 11);
    fb_draw_box(&fb, 0, 0, fb.width, fb.height, COL_MAGENTA);
    fb_draw_text(&fb, 3, 1, "LEVEL 3: THE GRAPH CITADEL  [VERTICES & EDGES]", COL_YELLOW);
    static const char *graph_art[6] = {
        "     (V1)-------(V2)     ",
        "     /  \\       /  \\    ",
        "  (V6)   \\     /   (V3) ",
        "     \\    (V5)     /    ",
        "      \\  /   \\   /     ",
        "       (V4)----(*)       "
    };
    fb_draw_tilemap(&fb, 4, 3, graph_art, 6, COL_CYAN);
    sprite_blit_hero(&fb, 38, 4);
    fb_draw_text(&fb, 50, 4, "SUM deg(v) = 2|E|", COL_GREEN);
    fb_draw_text(&fb, 50, 6, "TREE: |E| = n - 1", COL_YELLOW);
    render_present(&fb, cfg);
}

void run_level_3(GameState *state, const EngineConfig *cfg) {
    state->current_level = 3;
    render_clear_screen(cfg);
    draw_level3_scene(cfg);

    printf("\nQ5: Three sky-bridges connect the Outer Vertex. How do you traverse?\n");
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
    printf("\n>> Level 3 Complete! chosen3 = (%c & %c) -> code %u\n",
           state->q_answers[4], state->q_answers[5], (unsigned)state->chosen[2]);
}