# Chess Engine Roadmap

Learning project: a chess engine in C17, a Flutter app for testing, and later an ESP32 board-game device.
Edit freely. Mark the current spot with **← now**.

## Stages

1. **C basics and board**: types, arrays, modules, tests, build system, memory, bitwise ✅
2. **Rules and legal moves**: move generation, make/unmake, FEN parsing, perft, clean C API **← now**
   - Then: **small two-player Flutter + FFI prototype** (keep scope small)
3. **Bitboards and performance**
4. **First AI**: evaluation, minimax / alpha-beta, minimal UCI, time limit
5. **Stronger engine and difficulty levels**: move ordering, transposition table, iterative deepening; levels from beginner to strong, measured against other engines
6. **Flutter app**: play and test on PC, phone, maybe web

Long-term (not decided, details later):

7. **ESP32 port**: the engine runs on the device within its memory and speed limits
8. **Device platform**: screen UI, menus, saved user data, settings, updates; each game is a separate module
9. **More games and multiplayer**: other board games, two devices over Bluetooth or online
10. **Hardware**: parts, case, battery, buttons, screen

Notes:

- Keep the C code portable: no malloc in the engine, fixed-size arrays, nothing OS-specific.
- Buy ESP32 hardware only when we get there.

## Stage 1 (done)

Setup, compile pipeline, GDB, types, enums, arrays, modules, CMake/CTest, pointers, structs,
memory and sanitizers, bitwise operations, review.
**Result:** a board that resets, prints from both sides, writes FEN placement, with 3 test programs.

## Stage 2: Rules and legal moves

**Goal:** the engine knows every chess rule. Give it any position, it lists exactly the legal moves.
**At the end you have:** a tested move generator (perft-verified) and a small C API Flutter can call.

| # | Topic | You learn | You get | Status |
|---|---|---|---|---|
| 1 | Full position state and `Move` | struct design, bit flags | castling rights, en passant, move counters, a `Move` type | done |
| 2 | FEN parsing (all 6 fields) | string parsing, error codes | load any position from text | done |
| 3 | Move list, pawns, knights, king | offset tables, board edges | first generated moves | done |
| 4 | Bishops, rooks, queens | ray loops | all normal moves | done |
| 5 | Castling, en passant, promotion | special cases | all moves (pseudo-legal) | done |
| 6 | make / unmake move | saving and restoring state | play moves and take them back | done |
| 7 | Check and legality | "is square attacked?" | legal moves only, check, mate, stalemate | done |
| 8 | Perft | recursion, testing against known numbers | proof the generator is correct | done |
| 9 | Clean C API | API design, buffer sizes, error codes | `game.h`, ready for FFI | done |
| 10 | Stage review | | | **← now** |

*Pseudo-legal:* follows how pieces move, but may leave your own king in check. Lesson 7 filters those out.

## Rules we agreed on

- Board: `int8_t squares[64]`, **a1 = 0**, h8 = 63. Pieces: 0 empty, + white, - black.
- Use `square_index` / `square_file` / `square_rank` and `BOARD_W` / `BOARD_H`, no raw `8` / `7`.
- Naming: `module_verb_object`, snake_case (`board_reset`, `fen_format`).
- The engine never prints. CLI, tests and Flutter use the engine, never the other way around.
- Tests live in `tests/`, each test file has its own `main` and starts with `#undef NDEBUG`.

## Open cleanups (do when it fits)

- Output buffers: functions like `fen_format` should also take the buffer size and return an error instead of overflowing (Stage 2, lesson 9)
- GameStatus_DRAW_{sth} is dont completed yet. Shodul add new draw status. THREEFOLD_REPETITION, INSUFFICIENT_MATERIAL, AGREEMENT

## Deferred: game end conditions

- Insufficient material draw: engine, computed from the board
- Threefold repetition: needs position history (with Zobrist hashing)
- Draw by agreement, resignation, timeout, timeout vs. insufficient material: game manager / API layer (lesson 9), not the engine
- Then remove the values the engine can't compute from `GameStatus`
