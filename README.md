Porject 

## Ending Formula (`1..18`)
Each level's 2 questions `(q_odd, q_even)` with options `a, b, c` map to base-3 integer codes `chosen_k = (q_odd * 3 + q_even) + 1` in `{1..9}`.

- **Bitwise XOR Signature**: `X = (chosen1 ^ chosen2 ^ chosen3 ^ chosen4)` (spans `0..15`)
- **Puzzle Mastery Tier**: `T = 0` (`<3` solved), `1` (`3..5` solved), or `2` (`6..8` solved)
- **Final Ending ID**: `Ending = ((X + T) mod 18) + 1` — mathematically verified by `make test` to reach all 18 unique endings.

## Team Contributions (60 Commits — 15 per Member)
- **Member 1 (Engine Lead)**: 15 commits — build system, `config.ini`, 2D framebuffer, ANSI renderer, input/time utilities, main loop.
- **Member 2 (Levels 1-2)**: 15 commits — `game_types.h`, Level 1 (Logic), Level 2 (Set Theory), tile-map scenes, docs.
- **Member 3 (Levels 3-4)**: 15 commits — `puzzle_util`, Level 3 (Graph Theory), Level 4 (Combinatorics), hint polish, docs.
- **Member 4 (Endings & QA)**: 15 commits — retro sprites, XOR ending engine, all 18 unique endings, stats log, unit test suite, docs.
