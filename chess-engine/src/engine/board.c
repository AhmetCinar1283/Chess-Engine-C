#include "engine/board.h"

#include <stdlib.h>
#include <string.h>

static const char alphabet[] = "abcdefgh";

void board_reset(Board *board)
{
    board->side_to_move = Color_WHITE;

    board->squares[0] = PieceType_ROOK * Color_WHITE;
    board->squares[1] = PieceType_KNIGHT * Color_WHITE;
    board->squares[2] = PieceType_BISHOP * Color_WHITE;
    board->squares[3] = PieceType_QUEEN * Color_WHITE;
    board->squares[4] = PieceType_KING * Color_WHITE;
    board->squares[5] = PieceType_BISHOP * Color_WHITE;
    board->squares[6] = PieceType_KNIGHT * Color_WHITE;
    board->squares[7] = PieceType_ROOK * Color_WHITE;

    for (int i = 8; i < 16; i++)
    {
        board->squares[i] = PieceType_PAWN * Color_WHITE;
    };

    for (int i = 16; i < 48; i++)
    {
        board->squares[i] = PieceType_EMPTY;
    };

    for (int i = 48; i < 56; i++)
    {
        board->squares[i] = PieceType_PAWN * Color_BLACK;
    };

    board->squares[56] = PieceType_ROOK * Color_BLACK;
    board->squares[57] = PieceType_KNIGHT * Color_BLACK;
    board->squares[58] = PieceType_BISHOP * Color_BLACK;
    board->squares[59] = PieceType_QUEEN * Color_BLACK;
    board->squares[60] = PieceType_KING * Color_BLACK;
    board->squares[61] = PieceType_BISHOP * Color_BLACK;
    board->squares[62] = PieceType_KNIGHT * Color_BLACK;
    board->squares[63] = PieceType_ROOK * Color_BLACK;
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
