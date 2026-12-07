#ifndef CHESS_ENGINE_MOVE_INCLUDED
#define CHESS_ENGINE_MOVE_INCLUDED

#include "engine/board.h"

#include <stdint.h>
#include <stdbool.h>


enum MoveFlags {
    MoveFlag_MOVE = 0,
    MoveFlag_CAPTURE = 1u << 0,
    MoveFlag_CASTLE = 1u << 1,
    MoveFlag_DOUBLE_PUSH = 1u << 2,
    MoveFlag_EN_PASSANT = 1u << 3,
};

typedef struct Move
{
    uint8_t from_square;
    uint8_t to_square;
    
    enum PieceType promotion;
    enum MoveFlags flag;

} Move;


/**
 * @brief turn moves to uci string
 * 
 * @param move Move type
 * @param out minimum 6 length string "h7h8q" (q for promotion moves)
 * @return out on success, NULL for invalid squares or promotion
 */
char *move_to_uci(Move move, char *out);

#endif