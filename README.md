# 18 Destinies: Discrete Mathematics Text-Based Adventure Game (C99)

An interactive 4-level C99 text-based adventure game with a custom retro 2D ANSI framebuffer engine inspired by [Falconerd/engine-from-scratch](https://github.com/Falconerd/engine-from-scratch).

## Build & Run

### macOS / Linux Terminal
```sh
cd 18-Destinies-
make
./discrete_adventure
```

### Windows (MinGW)
```bat
cd 18-Destinies-
mingw32-make
.\discrete_adventure.exe
```

Enter your name or press Return for **Adventurer**. Each level alternates a story choice (`a`, `b`, or `c`) with an integer puzzle, twice. Type `h` at any puzzle for a hint (costs 25 score points once per puzzle and uses no attempt). A correct answer earns 125 points.

For a quick playtest with plain terminal output and no history entry, run `./discrete_adventure --fast --no-color --no-log`.

<details>
<summary>Playtest answers and a route to Ending 18 (spoilers)</summary>

| Level | Four entries | Math |
| --- | --- | --- |
| 1 | `a`, `1`, `a`, `1` | Truth evaluation and De Morgan's law |
| 2 | `a`, `26`, `a`, `32` | Set union and power set |
| 3 | `b`, `9`, `c`, `14` | Vertex degrees and tree edges |
| 4 | `c`, `8`, `c`, `20` | Pigeonhole principle and combinations |

The four choice codes are 1, 1, 6, and 9 (`XOR = 15`). Solving all eight puzzles gives tier `T = 2` and **Ending 18: Grand Mathematician Supreme**.
</details>

## Levels Overview
- **Level 1 — The Gates of Logic**: Choices Q1 & Q2 (`chosen[0]`) + compound implication & De Morgan's Law puzzles.
- **Level 2 — The Set-Theory Labyrinth**: Choices Q3 & Q4 (`chosen[1]`) + Inclusion-Exclusion (`|A U B| = 26`) & Power-Set (`2^5 = 32`) puzzles.
- **Level 3 — The Graph Citadel**: Choices Q5 & Q6 (`chosen[2]`) + Handshaking Lemma (`2|E| = 18 -> 9`) & Tree Edge (`15 - 1 = 14`) puzzles.
- **Level 4 — The Combinatorial Sanctum**: Choices Q7 & Q8 (`chosen[3]`) + Pigeonhole Principle (`7 + 1 = 8`) & Combinations (`C(6,3) = 20`) puzzles.

## Ending Formula (`1..18`)
Each level's 2 choices `(u, v)` map bijectively to base-3 codes `C = 3u + v + 1` in `{1..9}`:
- **Bitwise XOR Signature**: `X = chosen1 ^ chosen2 ^ chosen3 ^ chosen4` (`0..15`)
- **Puzzle Mastery Tier**: `T = 0` (`<3` solved), `1` (`3..5` solved), or `2` (`6..8` solved)
- **Final Ending ID**: `Ending = ((X + T) mod 18) + 1` — verified across all 59,049 trajectories in `tests/test_game.c`.

## Team Contributions (Section 04, Group 08)
- **Shafin Rahman (`shafinawake`) — Engine Lead (ID: 2233146642)**: Build system, `config`, 2D ANSI framebuffer, renderer, safe input/time utilities, main game loop.
- **Osama Ahmed Toha (`toha0010`) — Shared State & Levels 1–2 (ID: 2533395642)**: `game_types.h` (`GameState` & base-3 choice encoder), Level 1 (Logic), Level 2 (Set Theory), tile-map scenes, docs.
- **Musaddeq Ifaz Morshed (`ifaz1014`) — Puzzle Engine & Levels 3–4 (ID: 2621675642)**: `puzzle_util`, Level 3 (Graph Theory), Level 4 (Combinatorics), hint handling, docs.
- **Md Shadman Labib (`mdshadmanl4757-oss`) — Endings, Art & QA (ID: 2533570025)**: Retro sprites, bitwise XOR ending engine, all 18 unique endings, score/run log, automated unit test suite.
