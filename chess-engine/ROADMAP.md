# Chess Engine Roadmap

Learning project: a chess engine in C17 that runs on an ESP32. Later a board-game device.

## Stages

1. C basics and board ✅
2. Rules and legal moves ✅
3. ESP32 serial prototype: two players type moves over USB, first speed test **← now**
4. Bitboards and performance
5. First AI: evaluation, alpha-beta, minimal UCI, time limit
6. Stronger AI and difficulty levels; play against it on the ESP32

Later (not decided): device UI and settings, more games, multiplayer, hardware.

## Stage 3 lessons

Toolchain: ESP-IDF v6.1.1 (C, CMake, FreeRTOS). Firmware in `esp32/`, it reuses `src/engine` (no copies). UI: serial terminal only; the final device gets its own screen.

1. Setup and hello world: cross-compile, flash, serial monitor, `app_main`
2. Engine as an ESP-IDF component: does it build for Xtensa unchanged?
3. Read a line from serial safely ✅
4. Game loop: two players, `game.h` API, board, mate / stalemate message ✅
5. Speed test: perft on the device, `esp_timer`, `-O2` vs `-Os`, stack and heap use **← now**
6. Results into ROADMAP, commit

## Stage 4 notes

Goal: memory as well as speed. The engine should also fit smaller chips than the ESP32-S3 (set a RAM and stack budget first, then measure).

- `Move` is 12 bytes (two 4-byte enums + padding), so `MoveList` is 3076: shrink `Move` to 4 bytes.
- `game_make_move` keeps its `MoveList` alive while `update_status` makes a second one: about 6.7 KB of stack per move on the ESP32 (main task stack raised to 8192 for now).

## Done

- **Stage 1:** C, build, tests, memory, a basic board.
- **Stage 2:** legal moves (perft: 356M nodes, 0 errors), FEN, `game.h` API. PC speed: ~2.4M nodes/s (-O2).
- **Stage 3 baseline (perft depth 4 from start, 197281 nodes, ESP32-S3):**

  | Build | CPU | Time | Nodes/s |
  |---|---|---|---|
  | `-Og` | 160 MHz | 7662 ms | ~25.7k |
  | `-O2` | 160 MHz | 6213 ms | ~31.8k |
  | `-O2` | 240 MHz | 4141 ms | ~47.6k |

  PC (`-O2`) is ~2.4M nodes/s, about 50x faster.

## Hardware

- ESP32-S3-N16R8 (16 MB flash, 8 MB PSRAM), board YD-ESP32-23 v1.3, USB to PC.

## Rules

- Board: `int8_t squares[64]`, a1 = 0, h8 = 63. Pieces: 0 empty, + white, - black.
- Use `square_index` / `square_file` / `square_rank` and `BOARD_W` / `BOARD_H`, no raw 8 / 7.
- Names: `module_verb_object`, snake_case.
- Engine code is portable: no malloc, fixed-size arrays, nothing OS-specific. It never prints.
- Tests are in `tests/`, one `main` per file, start with `#undef NDEBUG`.

## Open

- `fen_format` has no size parameter: outside the engine use `game_get_fen`.
- `move_make` calls `square_from_name` up to 6 times per move: use constants when optimizing.
- Draws still missing: insufficient material (engine), threefold repetition (needs history).
- Agreement, resignation, timeout belong to the game layer: remove the unused `GameStatus` values.
