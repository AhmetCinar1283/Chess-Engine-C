#include <stdio.h>
#include "cli/print.h"
#include "engine/board.h"
#include "engine/fen.h"


#define alfabet "abcdefgh"




/**
 * @brief Maps an on-screen position to a board index.
 *
 * Screen positions are counted row by row, starting at the top left (0).
 *
 * @param undirected_index Screen position, from 0 to 63.
 * @param direction        1 for white's point of view, any other value for black's.
 * @return Index of the square in the board array.
 */
static int get_directed_index_of_piece(int undirected_index, int direction);



int get_directed_index_of_piece(int undirected_index, int direction)
{
    int row_i = undirected_index / 8;
    int col_i = undirected_index % 8;
    return direction == 1
               ? (7 - row_i) * 8 + (col_i)
               : (row_i) * 8 + (7 - col_i);
}




void print_board(int8_t *brd_int, char *brd_str, int direction)
{

    int poss = 0; // write position
    int notation_space = 3;
    for (int row_i = 0; row_i < BOARD_H; row_i++)
    {
        for (int col_i = -1; col_i < BOARD_W; col_i++) // 1 column for side notation
        {

            // Add Side Notations
            if (col_i < 0)
            {
                brd_str[poss++] = direction == 1
                                      ? '0' + 8 - row_i
                                      : '0' + row_i + 1;
                for (int i = 0; i < notation_space; i++)
                {
                    brd_str[poss++] = ' ';
                };
            }
            // Write Board
            else
            {
                int undirected_i = row_i * 8 + col_i;
                int piece_i = get_directed_index_of_piece(undirected_i, direction);

                int8_t piece = brd_int[piece_i];
                int p_color = get_piece_color(piece);
                int p_type = get_piece_type(piece);

                char p_fen_character = get_FEN_character(p_type, p_color);

                brd_str[poss++] = p_fen_character;
                brd_str[poss++] = col_i == BOARD_W - 1 ? '\n' : ' ';
            }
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
        brd_str[poss++] = direction == 1
                              ? alfabet[i]
                              : alfabet[7 - i];
        brd_str[poss++] = i == BOARD_W - 1 ? '\n' : ' ';
    }

    brd_str[poss] = '\0';
    printf("%s\n", brd_str);
}