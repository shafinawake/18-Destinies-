#include "engine/sprites.h"
#include <stdio.h>

static const char *ansi(const EngineConfig *cfg, const char *code) {
    return cfg->ansi_color ? code : "";
}

void sprite_draw_title_banner(const EngineConfig *cfg) {
    printf("%s", ansi(cfg, "\033[1;36m"));
    printf("============================================================================\n");
    printf("   ____  ___ ____   ____ ____  _____ _____ _____   __  __    _  _____ _   _ \n");
    printf("  |  _ \\|_ _/ ___| / ___|  _ \\| ____|_   _| ____| |  \\/  |  / \\|_   _| | | |\n");
    printf("  | | | || |\\___ \\| |   | |_) |  _|   | | |  _|   | |\\/| | / _ \\ | | | |_| |\n");
    printf("  | |_| || | ___) | |___|  _ <| |___  | | | |___  | |  | |/ ___ \\| | |  _  |\n");
    printf("  |____/|___|____/ \\____|_| \\_\\_____| |_| |_____| |_|  |_/_/   \\_\\_| |_| |_|\n");
    printf("%s", ansi(cfg, "\033[1;33m"));
    printf("           >> C RETRO 2D ADVENTURE ENGINE : THE 18 XOR ENDINGS <<           \n");
    printf("%s", ansi(cfg, "\033[1;36m"));
    printf("============================================================================\n");
    printf("%s", ansi(cfg, "\033[0m"));
}

void sprite_blit_hero(Framebuffer *fb, i32 ox, i32 oy) {
    static const char *hero[4] = {
        "  [O]  ",
        " /|#|\\ ",
        "  / \\  ",
        " _/ \\_ "
    };
    for (i32 r = 0; r < 4; ++r)
        fb_draw_text(fb, ox, oy + r, hero[r], COL_YELLOW);
}

void sprite_blit_gate(Framebuffer *fb, i32 ox, i32 oy) {
    static const char *gate[5] = {
        "  /=====\\  ",
        " ||  ^  || ",
        " || | | || ",
        " || |_| || ",
        "=========== "
    };
    for (i32 r = 0; r < 5; ++r)
        fb_draw_text(fb, ox, oy + r, gate[r], COL_CYAN);
}
