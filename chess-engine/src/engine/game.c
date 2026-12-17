#include "engine/game.h"
#include "engine/attack.h"
#include "engine/movegen.h"

/*
will check this conditions. but dont check yet:
    GameStatus_DRAW_THREEFOLD_REPETITION,
    GameStatus_DRAW_INSUFFICIENT_MATERIAL,
    GameStatus_DRAW_AGREEMENT
 */
enum GameStatus game_status(const Board *board)
{
    MoveList list = { .count = 0 };
    movelist_legal(board, &list);

    if (list.count == 0)
    {
        if (in_check(board, board->side_to_move))
            return GameStatus_CHECKMATE;
        else
            return GameStatus_STALEMATE;
    }

    if (board->halfmove_clock >= 100)
        return GameStatus_DRAW_FIFTY_MOVE_RULE;
    else
        return GameStatus_ONGOING;
}