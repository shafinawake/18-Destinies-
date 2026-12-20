# Discrete Mathematics: Text-Based Adventure Game (C)

An interactive 4-level C99 text-based adventure game with a custom retro 2D ANSI framebuffer engine inspired by [Falconerd/engine-from-scratch](https://github.com/Falconerd/engine-from-scratch).

## Playing in macOS Terminal

On macOS, open Terminal inside the cloned 18-Destinies- folder before running make.

Enter your name or press Return for **Adventurer**. Each level alternates a story choice with an integer puzzle, twice. Type one letter (`a`, `b`, or `c`) or the requested number and press Return. The maps are illustrations. Story choices set your ending codes, and every valid choice advances the story.

Type `h` at a puzzle for a hint. It costs 25 score points once per puzzle and uses no attempt. A correct answer earns 125 points. After two wrong numbers the seal opens and the run continues. After Level 4, read your epilogue, ending calculation, and score. Enter `y` to restart or `n` to quit. Ctrl-D on an empty input line also exits.

For a quick playtest with plain terminal output and no history entry, run `./discrete_adventure --fast --no-color --no-log`. A normal completed run appends one line to `run_history.log` in the working folder.

<details>
<summary>Playtest answers and a route to ending 18 (spoilers)</summary>

Enter each item separately and press Return. Each row alternates choice, answer, choice, answer.

| Level | Four entries | Math |
| --- | --- | --- |
| 1 | `a`, `1`, `a`, `1` | Truth evaluation and De Morgan's law |
| 2 | `a`, `26`, `a`, `32` | Set union and power set |
| 3 | `b`, `9`, `c`, `14` | Vertex degrees and tree edges |
| 4 | `c`, `8`, `c`, `20` | Pigeonhole principle and combinations |

The four choice codes are 1, 1, 6, and 9. Their XOR is 15. Solving all eight puzzles gives tier 2 and ending 18, **Grand Mathematician Supreme**.

</details>

## To run the game
Go to your folder where you are keeping it then run the following commands 
`cd 18-Destinies-`
`mingw32-make`
`.\discrete_adventure.exe`

## Levels 1 & 2 Overview
- **Level 1 :  The Gates of Logic**: Questions Q1 & Q2 (`a/b/c` -> `chosen1`) + Propositional Logic truth evaluation & De Morgan's Law puzzles.
- **Level 2 :  The Set-Theory Labyrinth**: Questions Q3 & Q4 (`a/b/c` -> `chosen2`) + Inclusion-Exclusion (`|A U B|`) & Power-Set cardinality (`2^|S|`) puzzles.

## Ending Formula (`1..18`)
Each level's 2 questions `(q_odd, q_even)` with options `a, b, c` map to base-3 integer codes `chosen_k = (q_odd * 3 + q_even) + 1` in `{1..9}`.

- **Bitwise XOR Signature**: `X = (chosen1 ^ chosen2 ^ chosen3 ^ chosen4)` (spans `0..15`)
- **Puzzle Mastery Tier**: `T = 0` (`<3` solved), `1` (`3..5` solved), or `2` (`6..8` solved)
- **Final Ending ID**: `Ending = ((X + T) mod 18) + 1` — mathematically verified by `make test` to reach all 18 unique endings.

## Team Contributions
- **Shafin Rahman(shafinawake) (Engine Lead)**: build system, `config.ini`, 2D framebuffer, ANSI renderer, input/time utilities, main loop.
- **Ahmed Toha(toha0010) (Levels 1-2)**: `game_types.h`, Level 1 (Logic), Level 2 (Set Theory), tile-map scenes, docs.
- **Shadman Labib(mdshadmanl4757-oss) (Levels 3-4)**: `puzzle_util`, Level 3 (Graph Theory), Level 4 (Combinatorics), hint polish, docs.
- **Ifaz Morshed(ifaz1014) (Endings & QA)**: retro sprites, XOR ending engine, all 18 unique endings, stats log, unit test suite, docs.
