#ifndef ENGINE_CONFIG_H
#define ENGINE_CONFIG_H

#include "engine/types.h"

typedef struct {
    i32 screen_width;
    i32 screen_height;
    bool ansi_color;
    bool unicode_art;
    bool fast_mode;
    bool save_log;
} EngineConfig;

void config_set_defaults(EngineConfig *cfg);
bool config_load(EngineConfig *cfg, const char *path);

#endif
