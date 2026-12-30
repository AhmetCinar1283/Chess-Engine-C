#ifndef CHESS_ENGINE_GAME_INCLUDED
#define CHESS_ENGINE_GAME_INCLUDED

#include <stddef.h>
#include "engine/board.h"
#include "engine/movegen.h"

typedef enum GameStatus
{
    GameStatus_ONGOING,
    GameStatus_CHECKMATE,
    GameStatus_STALEMATE,
    // GameStatus_TIMEOUT,
    GameStatus_DRAW_THREEFOLD_REPETITION,
    GameStatus_DRAW_INSUFFICIENT_MATERIAL,
    GameStatus_DRAW_FIFTY_MOVE_RULE,
    // GameStatus_DRAW_AGREEMENT,
    // GameStatus_DRAW_TIMEOUT_INSUFFICIENT_MATERIAL

    GameStatus_INVALID,
} GameStatus;

typedef struct Game
{
    enum GameStatus status;
    Board board;
} Game;

enum GameError
{
    GameError_OK,
    GameError_BAD_FEN,
    GameError_BAD_MOVE,
    GameError_UNEXPECTED_ERROR, // if occur bug
    GameError_GAME_OVER,
    GameError_BUFFER_TOO_SMALL,
    GameError_NULL_ARG,
};

// return error message
const char *game_error_str(enum GameError error);

// reset game and go start position
enum GameError game_reset(Game *game);

// start new game from fen string
enum GameError game_load_fen(Game *game, const char *fen);

// make move
enum GameError game_make_move(Game *game, const char *move_uci);

// return borads fen string
enum GameError game_get_fen(const Game *game, char *out, const size_t out_size);

// get moves that can make and return amount
enum GameError game_get_moves(const Game *game,
                              char (*out)[MOVE_UCI_SIZE],
                              size_t capacity,
                              int *count);
// get status of game
enum GameStatus game_get_status(const Game *game);

// get size of Game
size_t game_get_size(void);

/*
    FUTURE MAYVE
1. change mover side
2. change castle rules
3. change move numbers
*/

#endif