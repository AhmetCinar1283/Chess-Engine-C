#ifndef CHESS_ENGINE_FEN_INCLUDED
#define CHESS_ENGINE_FEN_INCLUDED
#include "engine/board.h"



/**
 * @brief Converts a piece to its FEN character.
 *
 * @param piece_type  Type of the piece, may be PieceType_EMPTY.
 * @param piece_clr Color of the piece. Ignored for empty squares.
 * @return Uppercase letter for white, lowercase otherwise,
 *         '.' for an empty square, '?' for an unknown piece type.
 */
char fen_piece_char(enum PieceType piece_type, enum Color piece_clr);


/**
 * @brief Writes the piece placement field of the FEN notation.
 *
 * Only the first of the six FEN fields is produced.
 *
 * @param[in]  board Board struct
 * @param[out] fen_str String of FEN about board at least 72 bytes.
 */
void fen_write_placement(const Board *board, char *fen_str);


#endif