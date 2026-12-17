#ifndef CHESS_ENGINE_GAME_INCLUDED
#define CHESS_ENGINE_GAME_INCLUDED

#include "engine/board.h"

typedef enum GameStatus {
    GameStatus_ONGOING,
    GameStatus_CHECKMATE,
    GameStatus_STALEMATE,
    GameStatus_TIMEOUT,
    GameStatus_DRAW_THREEFOLD_REPETITION,
    GameStatus_DRAW_INSUFFICIENT_MATERIAL,
    GameStatus_DRAW_FIFTY_MOVE_RULE,
    GameStatus_DRAW_AGREEMENT,
    GameStatus_DRAW_TIMEOUT_INSUFFICIENT_MATERIAL
} GameStatus;

enum GameStatus game_status(const Board *board);


#endif