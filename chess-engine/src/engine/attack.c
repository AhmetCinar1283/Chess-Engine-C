#include "engine/attack.h"
#include "engine/piece_moves.h"

bool is_square_attacked(const Board *board, int8_t sq_idx, enum Color color)
{
    /**
     * note: dont forget care color (color means enemy color)
     * 
     * 1. check arround (for king and pawn)
     * 
     * 2. check L moves (for knight)
     * 
     * 3. check straight lines (for queen and rook)
     * 
     * 4. check diagonals (for queen and bishop)
     */
}

bool find_king(const Board *board, enum Color color)
{
    /**
     * for square_idx, square_piece in board.squares:
     *      square_piece == PieceType_KING and Color == color
     *      return square_idx
     */
}

bool in_check(const Board *board, enum Color color)
{
    /**
     * 1. find king
     * king_sq_idx = find_king(board, color)
     * 
     * 2. check if it is under attack
     * is_check = is_square_is_attacked(king_sq_idx, color * -1)
     * 
     * return is_check
     */
}