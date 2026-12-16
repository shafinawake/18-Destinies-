#include "game/puzzle_util.h"
#include "engine/input.h"
#include <stdio.h>

bool puzzle_validate_int(i32 given, i32 expected) {
    return given == expected;
}

bool puzzle_run_int(GameState *state, i32 puzzle_idx,
                    const char *title, const char *prompt,
                    const char *hint_text, i32 expected) {
    printf("\n--- %s ---\n", title);
    printf("%s\n", prompt);
    bool hint_shown = false;
    for (int tries = 0; tries < 2; ++tries) {
        bool hint = false;
        i32 ans = input_read_int("  Answer (integer, or 'h' for hint): ", &hint);
        if (hint) {
            if (!hint_shown) {
                state->hints_used++;
                hint_shown = true;
            }
            printf("  [Hint] %s\n", hint_text);
            tries--;
            continue;
        }
        if (puzzle_validate_int(ans, expected)) {
            printf("  [OK] Puzzle solved!\n");
            if (puzzle_idx >= 0 && puzzle_idx < NUM_PUZZLES) {
                state->puzzle_solved[puzzle_idx] = true;
            }
            state->puzzles_cleared++;
            return true;
        }
        if (tries == 0) printf("  [X] Incorrect (1 attempt remaining).\n");
    }
    printf("  [!] Seal forced open (expected answer: %d).\n", expected);
    return false;
}