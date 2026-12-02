# Chess Engine Roadmap

Learning project: a chess engine in C17, then a Flutter app (Dart FFI), then Stockfish analysis.
Edit freely. Mark the current spot with **← now**.

## Stages

1. **C basics and board**: types, arrays, modules, tests, build system, memory **← now**
2. **Rules and legal moves**: move generation, make/unmake, FEN parsing, perft, clean C API
   - Then: **small two-player Flutter + FFI prototype** (keep scope small)
3. **Bitboards and performance**
4. **First AI**: evaluation, minimax / alpha-beta, minimal UCI, time limit
5. **Advanced engine**: move ordering, transposition table, iterative deepening, ...
6. **Flutter app**
7. **Stockfish and analysis**
   - 7A: analysis (best moves, evaluation)
   - 7B: explanations (why a move is good or bad)

## Stage 1 lessons

| # | Topic | Status |
|---|---|---|
| 0 | Setup: Git, folders, tools | done |
| 1 | Compile pipeline, GDB basics | done |
| 2 | Types, enum, switch | done |
| 3 | Arrays, 1D board, printing, FEN piece placement | done |
| 4 | Modules (.h / .c), square coordinates, assert tests | done |
| 5 | CMake and CTest | done |
| 6 | Pointers and GDB | done |
| 7 | struct, const, clean board API | done |
| 8 | Memory (stack, heap, lifetime) and sanitizers (Clang) | done |
| 9 | Bitwise operations | |
| 10 | Stage review | **← now**  |

## Rules we agreed on

- Board: `int8_t board[64]`, **a1 = 0**, h8 = 63. Pieces: 0 empty, + white, - black.
- The engine never prints. CLI, tests and Flutter use the engine, never the other way around.
- Tests live in `tests/`, each test file has its own `main`.

## Open cleanups (do when it fits)

- Hardcoded `8` / `7` in places despite `BOARD_W`
- `board_reset` sets the back rank by hand
- `direction` could be `enum Color`
- Naming: `turn_squareLoc_to_*` mixes camelCase and snake_case
- Output buffers: functions like `fen_write_placement` should also take the buffer size and return an error instead of overflowing (Stage 2, C API cleanup)
