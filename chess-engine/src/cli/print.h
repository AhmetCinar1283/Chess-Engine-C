#ifndef CLI_PRINT_INCLUDED
#define CLI_PRINT_INCLUDED

#include <stdint.h>
#include "engine/board.h"

/**
 * @brief Renders the board with file and rank labels and prints it.
 *
 * @param[in]  board     Board
 * @param[out] brd_str   Buffer for the rendered text, at least 182 bytes.
 * @param      direction  Color_WHITE for white's point of view, Color_BLACK for black's.
 */
void print_board(const Board *board, char *brd_str, enum Color direction);

#endif