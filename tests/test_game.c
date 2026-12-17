#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game/game_types.h"
#include "game/ending_calc.h"
#include "game/endings_data.h"
#include "game/puzzle_util.h"
#include "game/stats.h"

static void test_choice_encoding(void) {
    assert(encode_choice_pair('a', 'a') == 1);
    assert(encode_choice_pair('a', 'b') == 2);
    assert(encode_choice_pair('b', 'c') == 6);
    assert(encode_choice_pair('c', 'a') == 7);
    assert(encode_choice_pair('c', 'c') == 9);
    printf("[PASS] Base-3 choice pair encoding (1..9) verified.\n");
}

static void test_puzzle_and_score(void) {
    assert(puzzle_validate_int(26, 26));
    assert(!puzzle_validate_int(25, 26));
    GameState st;
    memset(&st, 0, sizeof(st));
    st.puzzles_cleared = 8;
    st.hints_used = 1;
    assert(stats_compute_score(&st) == 975);
    st.puzzles_cleared = 0;
    st.hints_used = 5;
    assert(stats_compute_score(&st) == 0);
    printf("[PASS] Puzzle validator and score clamping verified.\n");
}

static void test_all_18_endings_reachable(void) {
    bool seen[NUM_ENDINGS + 1];
    memset(seen, 0, sizeof(seen));
    for (u8 c1 = 1; c1 <= 9; ++c1) {
        for (u8 c2 = 1; c2 <= 9; ++c2) {
            for (u8 c3 = 1; c3 <= 9; ++c3) {
                for (u8 c4 = 1; c4 <= 9; ++c4) {
                    for (i32 p = 0; p <= NUM_PUZZLES; ++p) {
                        i32 id = calc_ending_id(c1, c2, c3, c4, p);
                        assert(id >= 1 && id <= NUM_ENDINGS);
                        i32 tier = p < 3 ? 0 : (p < 6 ? 1 : 2);
                        assert(id == 1 + ((c1 ^ c2 ^ c3 ^ c4) + tier) % NUM_ENDINGS);
                        seen[id] = true;
                    }
                }
            }
        }
    }
    for (i32 i = 1; i <= NUM_ENDINGS; ++i) {
        assert(seen[i]);
        const EndingInfo *e = endings_get(i);
        assert(e->id == i && e->title && *e->title && e->epilogue && *e->epilogue);
        assert(e->archetype && *e->archetype);
    }
    printf("[PASS] All 18 endings verified reachable and populated.\n");
}

int main(void) {
    test_choice_encoding();
    test_puzzle_and_score();
    test_all_18_endings_reachable();
    printf("ALL TESTS PASSED!\n");
    return 0;
}
