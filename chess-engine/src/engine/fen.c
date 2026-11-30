#include <string.h>

#include "engine/fen.h"



void FEN_only_board(const Board *board, char *fen_str)
{
    if (fen_str == NULL || board == NULL)
    {
        return;
    }

    int poss = 0;

    for (int row_i = 0; row_i < BOARD_H; row_i++)
    {
        for (int col_i = 0; col_i < BOARD_W; col_i++)
        {
            int piece_i = (7 - row_i) * 8 + (col_i);
            enum Color piece_color = get_piece_color(board->squares[piece_i]);
            enum PieceType piece_type = get_piece_type(board->squares[piece_i]);

            fen_str[poss++] = get_FEN_character(piece_type, piece_color);
            if (col_i == BOARD_W-1 && row_i != BOARD_H - 1)
            {
                fen_str[poss++] = '/';
            }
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

char get_FEN_character(enum PieceType piece_type, enum Color piece_color)
{
    switch (piece_type)
    {
    case PieceType_PAWN:
        return (piece_color == Color_WHITE) ? 'P' : 'p';
    case PieceType_KNIGHT:
        return (piece_color == Color_WHITE) ? 'N' : 'n';
    case PieceType_BISHOP:
        return (piece_color == Color_WHITE) ? 'B' : 'b';
    case PieceType_ROOK:
        return (piece_color == Color_WHITE) ? 'R' : 'r';
    case PieceType_QUEEN:
        return (piece_color == Color_WHITE) ? 'Q' : 'q';
    case PieceType_KING:
        return (piece_color == Color_WHITE) ? 'K' : 'k';
    case PieceType_EMPTY:
        return '.';
    }
    return '?';
}
