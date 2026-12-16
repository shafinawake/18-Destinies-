#ifndef GAME_ENDING_CALC_H
#define GAME_ENDING_CALC_H

#include "game/game_types.h"

u8  calc_xor_signature(u8 c1, u8 c2, u8 c3, u8 c4);
i32 calc_puzzle_tier(i32 puzzles_cleared);
i32 calc_ending_id(u8 c1, u8 c2, u8 c3, u8 c4, i32 puzzles_cleared);
void ending_compute_state(GameState *state);

#endif
