#ifndef GAME_ENDINGS_DATA_H
#define GAME_ENDINGS_DATA_H

#include "engine/config.h"
#include "game/game_types.h"

typedef struct {
    i32 id;
    const char *title;
    const char *archetype;
    const char *epilogue;
} EndingInfo;

const EndingInfo *endings_get(i32 ending_id);
void endings_render_screen(const GameState *state, const EngineConfig *cfg);

#endif
