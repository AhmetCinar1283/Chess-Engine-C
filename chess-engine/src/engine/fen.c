#include <string.h>

#include "engine/fen.h"



void fen_write_placement(const Board *board, char *fen_str)
{
    if (fen_str == NULL || board == NULL)
    {
        return;
    }

    int poss = 0;

    for (int rank = BOARD_H-1; rank >= 0; rank--)
    {
        for (int file = 0; file < BOARD_W; file++)
        {
            int sq_i = square_index(file, rank);
            enum Color p_color = piece_color(board->squares[sq_i]);
            enum PieceType p_type = piece_type(board->squares[sq_i]);

            fen_str[poss++] = fen_piece_char(p_type, p_color);
        }
        if (rank != 0)
        {
            fen_str[poss++] = '/';
        }
    }

    fen_str[poss] = '\0';

    int empty_count = 0;
    poss = 0;
    int fen_len = strlen(fen_str);
    for (int i = 0; i < fen_len; i++)
    {
        if (fen_str[i] == '.')
        {
            empty_count++;
        }
        else
        {
            if (empty_count > 0)
            {
                fen_str[poss++] = '0' + empty_count;
                empty_count = 0;
            }
            fen_str[poss++] = fen_str[i];
        }
    }
    if (empty_count > 0)
    {
        fen_str[poss++] = '0' + empty_count;
    }

    fen_str[poss] = '\0';
}

char fen_piece_char(enum PieceType piece_type, enum Color piece_clr)
{
    switch (piece_type)
    {
    case PieceType_PAWN:
        return (piece_clr == Color_WHITE) ? 'P' : 'p';
    case PieceType_KNIGHT:
        return (piece_clr == Color_WHITE) ? 'N' : 'n';
    case PieceType_BISHOP:
        return (piece_clr == Color_WHITE) ? 'B' : 'b';
    case PieceType_ROOK:
        return (piece_clr == Color_WHITE) ? 'R' : 'r';
    case PieceType_QUEEN:
        return (piece_clr == Color_WHITE) ? 'Q' : 'q';
    case PieceType_KING:
        return (piece_clr == Color_WHITE) ? 'K' : 'k';
    case PieceType_EMPTY:
        return '.';
    }
    return '?';
}
