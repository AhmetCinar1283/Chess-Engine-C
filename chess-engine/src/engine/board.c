#include "engine/board.h"

#include <stdlib.h>
#include <string.h>

static const char alphabet[] = "abcdefgh";

static const enum PieceType back_rank[BOARD_W] = {
    PieceType_ROOK, PieceType_KNIGHT,
    PieceType_BISHOP, PieceType_QUEEN,
    PieceType_KING, PieceType_BISHOP,
    PieceType_KNIGHT, PieceType_ROOK};

void board_reset(Board *board)
{
    board->side_to_move = Color_WHITE;
    board->en_passant_sq = NO_SQUARE;
    board->castling_rights = CASTLE_ALL;
    board->halfmove_clock = 0;
    board->fullmove_number = 1;

    for (int i = 0; i < BOARD_W; i++)
    {
        // Whites
        board->squares[i] = back_rank[i] * Color_WHITE;
        board->squares[i + BOARD_W] = PieceType_PAWN * Color_WHITE;

        // Blacks
        board->squares[SQUARE_COUNT-BOARD_W + i] = back_rank[i] * Color_BLACK;
        board->squares[i + SQUARE_COUNT-(2*BOARD_W)] = PieceType_PAWN * Color_BLACK;
    }

    for (int i = 2*BOARD_W; i < SQUARE_COUNT-(2*BOARD_W); i++)
    {
        board->squares[i] = PieceType_EMPTY;
    }
}

enum PieceType piece_type(int8_t piece)
{
    return abs(piece);
}

enum Color piece_color(int8_t piece)
{
    return (piece > 0) ? Color_WHITE : (piece < 0) ? Color_BLACK
                                                   : Color_NONE;
}

int square_from_name(const char *loc_str)
{
    if (loc_str == NULL || loc_str[0] == '\0' || loc_str[1] == '\0' || loc_str[2] != '\0')
    {
        return NO_SQUARE;
    }

    const char *pos = strchr(alphabet, loc_str[0]);
    char rank_ch = loc_str[1];

    if (pos == NULL || rank_ch < '1' || rank_ch > '8')
    {
        return NO_SQUARE;
    }

    int file = (int)(pos - alphabet);
    int rank = rank_ch - '1';

    return square_index(file, rank);
}

char *square_to_name(int loc_idx, char *out_str)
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

// SQUARE HELPERS
int square_rank(int sq)
{
    return sq / BOARD_W;
}
int square_file(int sq)
{
    return sq % BOARD_W;
}
int square_index(int file, int rank)
{
    if (rank < 0 || rank > 7 || file < 0 || file > 7)
    {
        return NO_SQUARE;
    }
    return rank * BOARD_W + file;
}
