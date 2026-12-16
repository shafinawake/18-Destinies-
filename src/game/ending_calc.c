#include "game/ending_calc.h"

u8 calc_xor_signature(u8 c1, u8 c2, u8 c3, u8 c4) {
    return (u8)(c1 ^ c2 ^ c3 ^ c4);
}

i32 calc_puzzle_tier(i32 puzzles_cleared) {
    if (puzzles_cleared >= 6) return 2;
    if (puzzles_cleared >= 3) return 1;
    return 0;
}

i32 calc_ending_id(u8 c1, u8 c2, u8 c3, u8 c4, i32 puzzles_cleared) {
    u8 x = calc_xor_signature(c1, c2, c3, c4); /* 0..15 */
    i32 tier = calc_puzzle_tier(puzzles_cleared); /* 0..2 */
    return ((i32)x + tier) % NUM_ENDINGS + 1; /* 1..18 */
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
