#ifndef GAME_STATS_H
#define GAME_STATS_H

#include "engine/config.h"
#include "game/game_types.h"

i32  stats_compute_score(const GameState *state);
void stats_print_summary(const GameState *state, const EngineConfig *cfg);
bool stats_save_log(const GameState *state, const char *path);

#endif
