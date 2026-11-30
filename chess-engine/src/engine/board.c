#include "engine/board.h"

#include <stdlib.h>
#include <string.h>

static const char alphabet[] = "abcdefgh";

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

int turn_squareLoc_to_idx(const char *loc_str)
{
    if (loc_str == NULL
        || loc_str[0] == '\0' || loc_str[1] == '\0'
        || loc_str[2] != '\0')
    {
        return -1;
    }

    const char *pos = strchr(alphabet, loc_str[0]);
    char rank_ch = loc_str[1];

    if (pos == NULL || rank_ch < '1' || rank_ch > '8')
    {
        return -1;
    }

    int col_i = (int)(pos - alphabet);
    int row_i = rank_ch - '1';

    return row_i * BOARD_W + col_i;
}

char *turn_squareLoc_to_str(int loc_idx, char *out_str)
{
    if (out_str == NULL || loc_idx < 0 || loc_idx >= SQUARE_COUNT)
    {
        return NULL;
    }

    out_str[0] = alphabet[loc_idx % BOARD_W];
    out_str[1] = (char)('1' + (loc_idx / BOARD_W));
    out_str[2] = '\0';

    return out_str;
}
