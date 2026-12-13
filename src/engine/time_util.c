#include "engine/time_util.h"
#include <time.h>

void time_sleep_ms(const EngineConfig *cfg, u32 ms) {
    if (cfg && cfg->fast_mode) return;
    clock_t start = clock();
    clock_t ticks = (clock_t)((double)ms * (double)CLOCKS_PER_SEC / 1000.0);
    while ((clock() - start) < ticks) {
        /* portable busy-wait for short UI transitions */
    }
}
