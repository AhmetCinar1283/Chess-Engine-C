#ifndef CHESS_ENGINE_MOVEGEN_INCLUDED
#define CHESS_ENGINE_MOVEGEN_INCLUDED

#include "engine/board.h"
#include "engine/move.h"

#define MAX_MOVE_COUNT 256

typedef struct MoveList {
    Move moves[MAX_MOVE_COUNT];
    int count;
} MoveList;

/**
 * @brief Create list which include pseudo moves
 * 
 * @param board board struct
 * @param movelist is result list of the moves
 */
void movelist_pseudo(const Board *board, MoveList *movelist);


/**
 * @brief filter moves to pseudo moves to legal moves
 * 
 * @param board board entity
 * @param pseudo_moves list of pseudo moves
 */
void movelist_legal(const Board *board, MoveList *movelist);

#endif