#include "game/stats.h"
#include <stdio.h>

i32 stats_compute_score(const GameState *state) {
    i32 base = state->puzzles_cleared * 125;
    i32 penalty = state->hints_used * 25;
    i32 total = base - penalty;
    return (total < 0) ? 0 : total;
}

void stats_print_summary(const GameState *state, const EngineConfig *cfg) {
    (void)cfg;
    printf("  Player: %s | Puzzles: %d/8 | Hints: %d | Score: %d/1000\n",
           state->player_name, state->puzzles_cleared,
           state->hints_used, stats_compute_score(state));
}

bool stats_save_log(const GameState *state, const char *path) {
    (void)state; (void)path;
    return true;
}
