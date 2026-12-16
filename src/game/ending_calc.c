#include "game/ending_calc.h"
#include <stdio.h>

u8 calc_xor_signature(u8 c1, u8 c2, u8 c3, u8 c4) {
    return (u8)(c1 ^ c2 ^ c3 ^ c4);
}

i32 calc_puzzle_tier(i32 puzzles_cleared) {
    if (puzzles_cleared >= 6) return 2;
    if (puzzles_cleared >= 3) return 1;
    return 0;
}

i32 calc_ending_id(u8 c1, u8 c2, u8 c3, u8 c4, i32 puzzles_cleared) {
    u8 x = calc_xor_signature(c1, c2, c3, c4);
    i32 tier = calc_puzzle_tier(puzzles_cleared);
    return ((i32)x + tier) % NUM_ENDINGS + 1;
}

void ending_compute_state(GameState *state) {
    state->xor_result = calc_xor_signature(
        state->chosen[0], state->chosen[1],
        state->chosen[2], state->chosen[3]);
    state->ending_id = calc_ending_id(
        state->chosen[0], state->chosen[1],
        state->chosen[2], state->chosen[3],
        state->puzzles_cleared);
}

void format_bin4(u8 val, char out[5]) {
    for (int i = 0; i < 4; ++i) {
        out[i] = ((val >> (3 - i)) & 1) ? '1' : '0';
    }
    out[4] = '\0';
}

void ending_print_derivation(const GameState *state) {
    char b1[5], b2[5], b3[5], b4[5], bx[5];
    format_bin4(state->chosen[0], b1);
    format_bin4(state->chosen[1], b2);
    format_bin4(state->chosen[2], b3);
    format_bin4(state->chosen[3], b4);
    format_bin4(state->xor_result, bx);
    i32 tier = calc_puzzle_tier(state->puzzles_cleared);

    printf("\n--- DISCRETE MATH ENDING DERIVATION ---\n");
    printf("  Level 1 chosen1 (%c & %c) = %2u  [bin: %s]\n", state->q_answers[0], state->q_answers[1], (unsigned)state->chosen[0], b1);
    printf("  Level 2 chosen2 (%c & %c) = %2u  [bin: %s]\n", state->q_answers[2], state->q_answers[3], (unsigned)state->chosen[1], b2);
    printf("  Level 3 chosen3 (%c & %c) = %2u  [bin: %s]\n", state->q_answers[4], state->q_answers[5], (unsigned)state->chosen[2], b3);
    printf("  Level 4 chosen4 (%c & %c) = %2u  [bin: %s]\n", state->q_answers[6], state->q_answers[7], (unsigned)state->chosen[3], b4);
    printf("  XOR: (c1 ^ c2 ^ c3 ^ c4) = %2u  [bin: %s]\n", (unsigned)state->xor_result, bx);
    printf("  Puzzle Mastery Tier      = +%d  (%d/8 solved)\n", tier, state->puzzles_cleared);
    printf("  Final Ending Index       = ((%u + %d) mod 18) + 1 = ENDING #%d\n",
           (unsigned)state->xor_result, tier, state->ending_id);
}
