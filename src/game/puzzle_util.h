#ifndef GAME_PUZZLE_UTIL_H
#define GAME_PUZZLE_UTIL_H

#include "game/game_types.h"

bool puzzle_validate_int(i32 given, i32 expected);
bool puzzle_run_int(GameState *state, i32 puzzle_idx,
                    const char *title, const char *prompt,
                    const char *hint_text, i32 expected);

#endif