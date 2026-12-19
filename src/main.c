#include "engine/config.h"
#include "engine/input.h"
#include "engine/renderer.h"
#include "engine/sprites.h"
#include "game/game_types.h"
#include <stdio.h>
#include <string.h>

static void init_game_state(GameState *state) {
    memset(state, 0, sizeof(*state));
    strcpy(state->player_name, "Adventurer");
}

int main(void) {
    EngineConfig cfg;
    config_load(&cfg, "config.ini");

    GameState state;
    init_game_state(&state);

    render_clear_screen(&cfg);
    sprite_draw_title_banner(&cfg);
    printf("\nEnter your adventurer name (press Enter for 'Adventurer'): ");
    char name_buf[32];
    if (input_read_line(name_buf, sizeof(name_buf)) && name_buf[0] != '\0') {
        snprintf(state.player_name, sizeof(state.player_name), "%s", name_buf);
    }

    run_level_1(&state, &cfg);
    render_hud(&state, &cfg);
    time_sleep_ms(&cfg, 300);

    run_level_2(&state, &cfg);
    render_hud(&state, &cfg);
    return 0;
}
