#ifndef ENGINE_RENDERER_H
#define ENGINE_RENDERER_H

#include "engine/config.h"
#include "engine/framebuffer.h"
#include "game/game_types.h"

void render_clear_screen(const EngineConfig *cfg);
void render_present(const Framebuffer *fb, const EngineConfig *cfg);
void render_divider(const EngineConfig *cfg, ColorId color);
void render_hud(const GameState *state, const EngineConfig *cfg);

#endif