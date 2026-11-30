#include "engine/board.h"

#include <stdlib.h>

void get_start_position(int8_t *brd_int)
{
    brd_int[0] = PieceType_ROOK * Color_WHITE;
    brd_int[1] = PieceType_KNIGHT * Color_WHITE;
    brd_int[2] = PieceType_BISHOP * Color_WHITE;
    brd_int[3] = PieceType_QUEEN * Color_WHITE;
    brd_int[4] = PieceType_KING * Color_WHITE;
    brd_int[5] = PieceType_BISHOP * Color_WHITE;
    brd_int[6] = PieceType_KNIGHT * Color_WHITE;
    brd_int[7] = PieceType_ROOK * Color_WHITE;

    for (int i = 8; i < 16; i++)
    {
        brd_int[i] = PieceType_PAWN * Color_WHITE;
    };

    for (int i = 16; i < 48; i++)
    {
        brd_int[i] = PieceType_EMPTY * Color_NONE;
    };

    for (int i = 48; i < 56; i++)
    {
        brd_int[i] = PieceType_PAWN * Color_BLACK;
    };

    brd_int[56] = PieceType_ROOK * Color_BLACK;
    brd_int[57] = PieceType_KNIGHT * Color_BLACK;
    brd_int[58] = PieceType_BISHOP * Color_BLACK;
    brd_int[59] = PieceType_QUEEN * Color_BLACK;
    brd_int[60] = PieceType_KING * Color_BLACK;
    brd_int[61] = PieceType_BISHOP * Color_BLACK;
    brd_int[62] = PieceType_KNIGHT * Color_BLACK;
    brd_int[63] = PieceType_ROOK * Color_BLACK;
}


enum PieceType get_piece_type(int8_t piece)
{
    return abs(piece);
}

enum Color get_piece_color(int8_t piece)
{
    return (piece > 0) ? Color_WHITE : (piece < 0) ? Color_BLACK
                                                   : Color_NONE;
}