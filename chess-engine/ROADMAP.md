# Chess Engine Roadmap

Learning project: a chess engine in C17 that runs on an ESP32. Later a board-game device.

## Stages

1. C basics and board ✅
2. Rules and legal moves ✅
3. ESP32 serial prototype: two players type moves over USB, first speed test ✅
4. Undo, less memory, cheap speedups **← now**
5. **v1:** home screen and two-player chess in a PC simulator (window = screen, keyboard = buttons)
6. Second game (Reversi): settle the system-game API
7. Two devices: link two simulator windows, then two ESP32s; try a cheap screen on a breadboard
8. Final device: choose the board and parts, case, battery, factory reset, updates without internet

Every stage ends with something that works. New ideas go to the list below first.

Ideas (add only when really needed): player names and profile, clock, resume and replay a game, bitboards and AI, smaller and cheaper chips.

## Stage 4 lessons

Goal: less memory first, then speed. The engine should also fit chips smaller than the ESP32-S3. Measure before and after every step.

1. Undo: move history in `Game`, `game_undo`, `undo` command in the terminal **← now**
2. Smaller `Move`: 12 bytes to 4 (`MoveList` is 3076 bytes today)
3. Less stack: `game_make_move` and `update_status` each hold a `MoveList` (~6.7 KB per move on the ESP32), set a RAM and stack budget
4. Cheap speedups: first measure one move on the ESP32, then constants instead of `square_from_name` in `move_make`, king square
5. Threefold repetition, using the history from lesson 1

## Device layers (from Stage 5)

- **Engine:** rules of one game only (`src/engine`). No screen, no clock.
- **Game module:** everything about one game: its engine, drawing, cursor, turns, clock.
- **System:** what all games share: home screen, settings, profile, win animation, saves.
- **Platform:** screen, buttons, storage, link. The only part that changes between PC and device.

System-game API, first idea (details in Stage 5):

- System to game: start, button pressed, draw, stop; shared settings such as player names.
- Game to system: "finished" with the result (who won, or draw), "exit to home".

A game reports what happened, the system decides what to do about it. Rules and turns (a pass in Reversi, castling in chess) stay inside the game module. A game never calls another game or the hardware directly.

The simulator keeps the device's limits: same resolution, same colors, fixed memory budget.

## Done

- **Stage 1:** C, build, tests, memory, a basic board.
- **Stage 2:** legal moves (perft: 356M nodes, 0 errors), FEN, `game.h` API. PC speed: ~2.4M nodes/s (-O2).
- **Stage 3:** two-player game over USB serial, engine unchanged on the ESP32 (ESP-IDF v6.1.1, firmware in `esp32/`). Baseline: perft 4 from start in 4141 ms, ~47.6k nodes/s (`-O2`, 240 MHz), about 50x slower than the PC.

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
- Draws still missing: insufficient material (engine), threefold repetition (Stage 4, lesson 5).
- Agreement, resignation, timeout belong to the game layer: remove the unused `GameStatus` values.
