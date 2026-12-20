# Supporting Source Modules (`src/` & `tests/`)

All modular C99 headers, implementations, and unit tests are organized under `src/` and `tests/`:

- **Engine Core (`src/engine/` — Shafin Rahman, `shafinawake`)**: `types.h`, `config.h/.c`, `framebuffer.h/.c`, `renderer.h/.c`, `input.h/.c`, `time_util.h/.c`
- **State & Levels 1–2 (`src/game/` — Osama Ahmed Toha, `toha0010`)**: `game_types.h`, `level1.h/.c` (Propositional Logic & De Morgan), `level2.h/.c` (Set Theory & Power Set)
- **Puzzle Runner & Levels 3–4 (`src/game/` — Musaddeq Ifaz Morshed, `ifaz1014`)**: `puzzle_util.h/.c`, `level3.h/.c` (Graphs & Trees), `level4.h/.c` (Pigeonhole & Combinations)
- **Sprites, Endings & QA (`src/engine/`, `src/game/`, `tests/` — Md Shadman Labib, `mdshadmanl4757-oss`)**: `sprites.h/.c`, `ending_calc.h/.c`, `endings_data.h/.c`, `stats.h/.c`, `tests/test_game.c`, `tests/test_cli.sh`
