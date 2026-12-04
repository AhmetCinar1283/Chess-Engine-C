#include "engine/move.h"
#include "engine/fen.h"

#include <stdlib.h>
#include <string.h>

char *move_to_uci(Move move, char *out)
{
    char sq1[3];
    char sq2[3];

    char *sq1_out = square_to_name(move.from_square, sq1);
    char *sq2_out = square_to_name(move.to_square, sq2);
    if (sq1_out == NULL || sq2_out == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < 2; i++)
    {
        out[i] = sq1[i];
        out[i + 2] = sq2[i];
    }

    if (
        move.promotion == PieceType_QUEEN ||
        move.promotion == PieceType_ROOK ||
        move.promotion == PieceType_BISHOP ||
        move.promotion == PieceType_KNIGHT)
    {
        out[4] = fen_char_from_piece(move.promotion, Color_BLACK);
        out[5] = '\0';
    }
    else if (move.promotion == PieceType_EMPTY)
    {
        out[4] = '\0';
    }
    else
    {
        return NULL;
    }

    return out;
}