#include <stdio.h>
#include "cli/print.h"
#include "engine/board.h"
#include "engine/fen.h"


/**
 * Screen positions are counted row by row, starting at the top left (0).
 *
 * @param undirected_index Screen position, from 0 to 63.
 * @param direction        1 for white's point of view, any other value for black's.
 * @return Index of the square in the board array.
 */
static int get_directed_index_of_piece(int undirected_index, int direction);

static int get_directed_index_of_piece(int sq, int direction)
{
    return direction == Color_WHITE ? sq : SQUARE_COUNT - 1 - sq;
}

void print_board(const Board *board, char *brd_str, enum Color direction)
{

    int poss = 0; // write position
    int notation_space = 3;
    // for (int row_i = 0; row_i < BOARD_H; row_i++)
    // {
    //     for (int col_i = -1; col_i < BOARD_W; col_i++) // 1 column for side notation
    //     {

    //         // Add Side Notations
    //         if (col_i < 0)
    //         {
    //             brd_str[poss++] = direction == 1
    //                                   ? '0' + 8 - row_i
    //                                   : '0' + row_i + 1;
    //             for (int i = 0; i < notation_space; i++)
    //             {
    //                 brd_str[poss++] = ' ';
    //             };
    //         }
    //         // Write Board
    //         else
    //         {
    //             int undirected_i = row_i * 8 + col_i;
    //             int piece_i = get_directed_index_of_piece(undirected_i, direction);

    //             int8_t piece = board->squares[piece_i];
    //             int p_color = piece_color(piece);
    //             int p_type = piece_type(piece);

    //             char p_fen_character = fen_piece_char(p_type, p_color);

    //             brd_str[poss++] = p_fen_character;
    //             brd_str[poss++] = col_i == BOARD_W - 1 ? '\n' : ' ';
    //         }
    //     }
    // }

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

            char p_fen_character = fen_piece_char(p_type, p_color);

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