#include "engine/config.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include "engine/time_util.h"
#include "game/ending_calc.h"
#include "game/endings_data.h"
#include "game/game_types.h"
#include "game/level1.h"
#include "game/level2.h"
#include "game/level3.h"
#include "game/level4.h"
#include "game/stats.h"
#include <stdio.h>
#include <string.h>

static void init_game_state(GameState *state) {
    memset(state, 0, sizeof(*state));
    strcpy(state->player_name, "Adventurer");
}

static bool apply_cli_flags(EngineConfig *cfg, int argc, char **argv) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: discrete_adventure [--no-color] [--fast] [--no-log]\n");
            return false;
        }
        if (strcmp(argv[i], "--no-color") == 0) cfg->ansi_color = false;
        else if (strcmp(argv[i], "--fast") == 0) cfg->fast_mode = true;
        else if (strcmp(argv[i], "--no-log") == 0) cfg->save_log = false;
    }
    return true;
}

int main(int argc, char **argv) {
    EngineConfig cfg;
    config_load(&cfg, "config.ini");
    if (!apply_cli_flags(&cfg, argc, argv)) return 0;

    bool playing = true;
    while (playing) {
        GameState state;
        init_game_state(&state);

        render_clear_screen(&cfg);
        sprite_draw_title_banner(&cfg);
        printf("\nEnter your adventurer name (Enter for 'Adventurer'): ");
        char name_buf[32];
        if (input_read_line(name_buf, sizeof(name_buf)) && name_buf[0] != '\0') {
            snprintf(state.player_name, sizeof(state.player_name), "%s", name_buf);
        }

        run_level_1(&state, &cfg);
        render_hud(&state, &cfg);
        time_sleep_ms(&cfg, 250);

        run_level_2(&state, &cfg);
        render_hud(&state, &cfg);
        time_sleep_ms(&cfg, 250);

        run_level_3(&state, &cfg);
        render_hud(&state, &cfg);
        time_sleep_ms(&cfg, 250);

        run_level_4(&state, &cfg);
        render_hud(&state, &cfg);
        time_sleep_ms(&cfg, 250);

        ending_compute_state(&state);
        endings_render_screen(&state, &cfg);
        stats_print_summary(&state, &cfg);
        if (cfg.save_log) stats_save_log(&state, "run_history.log");

        printf("\nPlay again? (y/n): ");
        char again[16];
        if (!input_read_line(again, sizeof(again)) || (again[0] != 'y' && again[0] != 'Y')) {
            playing = false;
        }
    }
    printf("\nThanks for playing Discrete Math Adventure!\n");
    return 0;
}

