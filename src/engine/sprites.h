#ifndef ENGINE_SPRITES_H
#define ENGINE_SPRITES_H

#include "engine/config.h"
#include "engine/framebuffer.h"

void sprite_draw_title_banner(const EngineConfig *cfg);
void sprite_blit_hero(Framebuffer *fb, i32 ox, i32 oy);
void sprite_blit_gate(Framebuffer *fb, i32 ox, i32 oy);
void sprite_blit_level_emblem(Framebuffer *fb, i32 level, i32 ox, i32 oy);
void sprite_blit_crown(Framebuffer *fb, i32 ox, i32 oy);

#endif
