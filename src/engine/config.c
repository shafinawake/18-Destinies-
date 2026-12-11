#include "engine/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void config_set_defaults(EngineConfig *cfg) {
    cfg->screen_width  = 76;
    cfg->screen_height = 22;
    cfg->ansi_color    = true;
    cfg->unicode_art   = true;
    cfg->fast_mode     = false;
    cfg->save_log      = true;
}

bool config_load(EngineConfig *cfg, const char *path) {
    config_set_defaults(cfg);
    FILE *fp = fopen(path, "r");
    if (!fp) return false;

    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;
        char key[64];
        int val = 0;
        if (sscanf(line, "%63[^=]=%d", key, &val) == 2) {
            if (strcmp(key, "screen_width") == 0 && val >= 60 && val <= FB_MAX_WIDTH)
                cfg->screen_width = val;
            else if (strcmp(key, "screen_height") == 0 && val >= 16 && val <= FB_MAX_HEIGHT)
                cfg->screen_height = val;
            else if (strcmp(key, "ansi_color") == 0)
                cfg->ansi_color = (val != 0);
            else if (strcmp(key, "unicode_art") == 0)
                cfg->unicode_art = (val != 0);
            else if (strcmp(key, "fast_mode") == 0)
                cfg->fast_mode = (val != 0);
            else if (strcmp(key, "save_log") == 0)
                cfg->save_log = (val != 0);
        }
    }
    fclose(fp);
    return true;
}