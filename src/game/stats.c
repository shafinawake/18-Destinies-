#include "game/stats.h"
#include "engine/renderer.h"
#include <stdio.h>

i32 stats_compute_score(const GameState *state) {
    i32 base = state->puzzles_cleared * 125;
    i32 penalty = state->hints_used * 25;
    i32 total = base - penalty;
    return (total < 0) ? 0 : total;
}

void stats_print_summary(const GameState *state, const EngineConfig *cfg) {
    render_divider(cfg, COL_CYAN);
    printf("  RUN SUMMARY — Player: %s | Puzzles: %d/8 | Hints: %d | Score: %d/1000\n",
           state->player_name, state->puzzles_cleared,
           state->hints_used, stats_compute_score(state));
    printf("  Choice Trail: Q1=%c Q2=%c | Q3=%c Q4=%c | Q5=%c Q6=%c | Q7=%c Q8=%c\n",
           state->q_answers[0], state->q_answers[1],
           state->q_answers[2], state->q_answers[3],
           state->q_answers[4], state->q_answers[5],
           state->q_answers[6], state->q_answers[7]);
    render_divider(cfg, COL_CYAN);
}

bool stats_save_log(const GameState *state, const char *path) {
    FILE *fp = fopen(path, "a");
    if (!fp) return false;
    int written = fprintf(fp, "player=%s choices=%c%c,%c%c,%c%c,%c%c codes=%u,%u,%u,%u xor=%u puzzles=%d ending=%d score=%d\n",
            state->player_name,
            state->q_answers[0], state->q_answers[1],
            state->q_answers[2], state->q_answers[3],
            state->q_answers[4], state->q_answers[5],
            state->q_answers[6], state->q_answers[7],
            (unsigned)state->chosen[0], (unsigned)state->chosen[1],
            (unsigned)state->chosen[2], (unsigned)state->chosen[3],
            (unsigned)state->xor_result, state->puzzles_cleared,
            state->ending_id, stats_compute_score(state));
    int closed = fclose(fp);
    return written >= 0 && closed == 0;
}
