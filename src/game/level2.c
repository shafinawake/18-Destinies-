#include "game/level2.h"
#include "engine/framebuffer.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include <stdio.h>

static void draw_level2_scene(const EngineConfig *cfg) {
    Framebuffer fb;
    fb_init(&fb, cfg->screen_width, 11);
    fb_draw_box(&fb, 0, 0, fb.width, fb.height, COL_GREEN);
    fb_draw_text(&fb, 3, 1, "LEVEL 2: THE SET-THEORY LABYRINTH  [VENN REALM]", COL_YELLOW);
    static const char *venn[6] = {
        "   .-----.   .-----.   ",
        "  /   A   \\ /   B   \\  ",
        " |   12  ( 6 )   8   | ",
        "  \\       / \\       /  ",
        "   '-----'   '-----'   ",
        "    |A U B| = ?        "
    };
    fb_draw_tilemap(&fb, 4, 3, venn, 6, COL_CYAN);
    sprite_blit_hero(&fb, 38, 4);
    fb_draw_text(&fb, 50, 4, "P(S) = 2^|S|", COL_MAGENTA);
    fb_draw_text(&fb, 50, 6, "[SUBSET MAZE]", COL_GREEN);
    render_present(&fb, cfg);
}

static void level2_puzzle3(GameState *state) {
    printf("\n--- PUZZLE 3 (Inclusion-Exclusion Principle) ---\n");
    printf("In a guild of scholars: |A| = 18 know Logic, |B| = 14 know Graphs,\n");
    
    printf("and |A n B| = 6 know both. What is |A U B|?\n");
    
    for (int tries = 0; tries < 2; ++tries) {
        bool hint = false;
        
        i32 ans = input_read_int("  Answer (or 'h'): ", &hint);
        
        if (hint) {
            state->hints_used++;
            printf("  [Hint] |A U B| = |A| + |B| - |A n B| = 18 + 14 - 6.\n");
            
            tries--;
            continue;
            
        }
        if (ans == 26) {
            printf("  [OK] Venn Fountain illuminates the bridge!\n");
            state->puzzle_solved[2] = true;
            state->puzzles_cleared++;
            return;
        }
        printf("  [X] Incorrect. Check the overlap.\n");
    }
    
    printf("  [!] Fountain forced open (correct answer: 26).\n");
}


static void level2_puzzle4(GameState *state) {
    printf("\n--- PUZZLE 4 (Power Set Cardinality) ---\n");
    printf("A mystic rune set S = {alpha, beta, gamma, delta, epsilon} has |S| = 5.\n");
    
    printf("How many total subsets are in the power set P(S)?\n");
    
    for (int tries = 0; tries < 2; ++tries) {
        
        bool hint = false;
        i32 ans = input_read_int("  Answer (or 'h'): ", &hint);
        
        if (hint) {
            state->hints_used++;
            printf("  [Hint] A set of size n has |P(S)| = 2^n subsets.\n");
            tries--;
            continue;
        }
        
        if (ans == 32) {
            printf("  [OK] All 32 subset runes align! Exit unlocked.\n");
            state->puzzle_solved[3] = true;
            state->puzzles_cleared++;
            return;
        }
        
        printf("  [X] Incorrect. Try again.\n");
    }
    printf("  [!] Seal cracked with penalty (correct answer: 32).\n");
}


void run_level_2(GameState *state, const EngineConfig *cfg) {
    state->current_level = 2;  /* start level 2 */
    render_clear_screen(cfg);
    draw_level2_scene(cfg);
    
    printf("[LEVEL 2: THE SET-THEORY LABYRINTH]\n");
    printf("Overlapping crystalline rings form a maze of subsets and intersections.\n");
    


    printf("Q3: Three shifting corridors surround the Venn Fountain. Which do you enter?\n");
    
    printf("  (a) The Union Corridor:  gathers every clue from all halls.\n");
    
    printf("  (b) The Intersection Vault:  narrow, keeping only shared truths.\n");
    
    printf("  (c) The Complement Passage:  walks through everything left unseen.\n");
    
    state->q_answers[2] = input_read_abc("  Your choice (a/b/c): ");
    level2_puzzle3(state);
    

    printf("\nQ4: A Pedestal offers one Set Relic for the Citadel ahead:\n");
    printf("  (a) The Power-Set Prism:  multiplies possibilities by 2^n.\n");
    printf("  (b) The Bijection Key:  maps every lock one-to-one.\n");
    printf("  (c) The Empty-Set Cloak:  renders you invisible to guards.\n");
    state->q_answers[3] = input_read_abc("  Your choice (a/b/c):  ");
    
    state->chosen[1] = encode_choice_pair(state->q_answers[2], state->q_answers[3]);
    
    level2_puzzle4(state);
    
    printf("\n>> Level 2 Complete! chosen2 = (%c & %c) -> code %u\n",
           state->q_answers[2], state->q_answers[3], (unsigned)state->chosen[1]);
}
