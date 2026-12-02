#ifndef CLI_PRINT_INCLUDED
#define CLI_PRINT_INCLUDED

#include <stdint.h>
#include "engine/board.h"

/**
 * @brief Renders the board with file and rank labels and prints it.
 *
 * @param[in]  board     Board
 * @param[out] brd_str   Buffer for the rendered text, at least 182 bytes.
 * @param      direction 1 for white's point of view, -1 for black's.
 */
void print_board(const Board *board, char *brd_str, int direction);

#endif