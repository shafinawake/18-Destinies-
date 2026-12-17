#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game/game_types.h"
#include "game/ending_calc.h"
#include "game/endings_data.h"

static void test_all_18_endings_reachable(void) {
    bool seen[NUM_ENDINGS + 1];
    memset(seen, 0, sizeof(seen));
    for (u8 c1 = 1; c1 <= 9; ++c1) {
        for (u8 c2 = 1; c2 <= 9; ++c2) {
            for (u8 c3 = 1; c3 <= 9; ++c3) {
                for (u8 c4 = 1; c4 <= 9; ++c4) {
                    for (i32 p = 0; p <= 8; p += 3) {
                        i32 id = calc_ending_id(c1, c2, c3, c4, p);
                        assert(id >= 1 && id <= NUM_ENDINGS);
                        seen[id] = true;
                    }
                }
            }
        }
    }
    for (i32 i = 1; i <= NUM_ENDINGS; ++i) {
        assert(seen[i]);
        const EndingInfo *e = endings_get(i);
        assert(e->id == i && e->title && e->epilogue);
    }
    printf("[PASS] All 18 endings verified reachable and populated.\n");
}

int main(void) {
    test_all_18_endings_reachable();
    return 0;
}
