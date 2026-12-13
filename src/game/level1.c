#include "game/level1.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include <stdio.h>

static void level1_puzzle1(GameState *state) {
    printf("\n--- PUZZLE 1(Propositional Logic) ---\n");
    printf("Let P = 1 (True), Q = 0 (False), R = 1 (True).\n");
    printf("Evaluate: ((P -> Q) OR (NOT Q AND R))\n");
    printf("Enter 1 for True or 0 for False (or 'h' for hint):\n");
    
    for (int tries = 0; tries < 2; ++tries) {
        bool hint = false;
        
        i32 ans = input_read_int("  Answer: ", &hint);
        
        if (hint) {
            state->hints_used++;
            printf("  [Hint] P->Q is 0, while NOT Q is 1 and (1 AND 1) = 1.\n");
            tries--;
            continue;
            
        }
        
        if (ans == 1) {
            printf(" [OK] Logic Lock clicks open!\n");
            state->puzzle_solved[0] = true;
            state->puzzles_cleared++;
            
            return;
            
        }
        
        printf("[X] Incorrect.Try one more time.\n");
    }
    printf("  [!] Lock bypassed with penalty (correct value: 1).\n");
}


void run_level_1(GameState *state, const EngineConfig *cfg) {
    state->current_level = 1;
    render_clear_screen(cfg);
    printf("[LEVEL 1: THE GATES OF LOGIC]\n");
    
    printf("You stand before the twin Boolean Pillars guarding the Citadel.\n\n");

    printf("Q1: Three inscribed archways glow ahead. Which path do you take?\n");
    printf("  (a) The Conjunction Arch: steady, requiring every seal to hold true.\n");
    printf("  (b) The Disjunction Arch:  bold, opening if even one torch burns.\n");
    printf("  (c) The Implication Arch:  cunning, trading premise for consequence.\n");
    
    state->q_answers[0] = input_read_abc("  Your choice (a/b/c): ");
    level1_puzzle1(state);

    printf("\nQ2: A Sentinel asks what tool you carry into the inner hall:\n");
    printf("  (a) The Truth Lantern: reveals hidden contradictions.\n");
    printf("  (b) The Axiomatic Blade: cuts away redundant premises.\n");
    printf("  (c) The Mirror of Duals : flips AND into OR at will.\n");
    state->q_answers[1] = input_read_abc("  Your choice (a/b/c): ");
    state->chosen[0] = encode_choice_pair(state->q_answers[0], state->q_answers[1]);
}
