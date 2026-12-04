#include <stdio.h>
#include "cli/print.h"
#include "engine/board.h"
#include "engine/fen.h"


void print_board(const Board *board, enum Color direction)
{
    char brd_str[182];
    int poss = 0; // write position
    int notation_space = 3;

    for (int row = 0; row < BOARD_H; row++)
    {
        int rank = direction == Color_WHITE
                       ? BOARD_W - row - 1
                       : row;

        brd_str[poss++] = '0' + rank + 1;

        for (int i = 0; i < notation_space; i++)
        {
            brd_str[poss++] = ' ';
        };

        for (int col = 0; col < BOARD_W; col++)
        {
            int file = direction == Color_WHITE
                           ? col
                           : BOARD_H - col - 1;

            int piece_i = square_index(file, rank);

            int8_t piece = board->squares[piece_i];
            enum Color p_color = piece_color(piece);
            enum PieceType p_type = piece_type(piece);

            char p_fen_character = fen_char_from_piece(p_type, p_color);

            brd_str[poss++] = p_fen_character;
            brd_str[poss++] = col == BOARD_W - 1 ? '\n' : ' ';
        }
    }

    // Add Bottom Notations
    brd_str[poss++] = '\n';
    for (int i = 0; i < notation_space + 1; i++)
    {
        brd_str[poss++] = ' ';
    };

    for (int i = 0; i < BOARD_W; i++)
    {
        brd_str[poss++] = direction == Color_WHITE
                              ? 'a' + i
                              : 'h' - i;
        brd_str[poss++] = i == BOARD_W - 1 ? '\n' : ' ';
    }

    brd_str[poss] = '\0';
    printf("%s\n", brd_str);
}