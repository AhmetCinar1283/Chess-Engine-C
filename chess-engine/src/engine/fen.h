#ifndef CHESS_ENGINE_FEN_INCLUDED
#define CHESS_ENGINE_FEN_INCLUDED
#include "engine/board.h"

enum FenError
{
    FenError_OK = 0,
    FenError_Invalid_Piece = 1,
    FenError_Out_of_Board = 2,
    FenError_Invalid_Square = 3,
    FenError_Invalid_SideToMove = 4,
    FenError_Invalid_Castles = 5,
    FenError_Invalid_MoveCount = 6,
    FenError_ToLongFen = 7,
    FenError_Invalid_Input = 8,
    FenError_MissingSpace = 9,
};

enum FenChar
{
    FenChar_EMPTY = '.',
    FenChar_PAWN = 'p',
    FenChar_KNIGHT = 'n',
    FenChar_BISHOP = 'b',
    FenChar_ROOK = 'r',
    FenChar_QUEEN = 'q',
    FenChar_KING = 'k',
    FenChar_INVALID = '\0'
};


/**
 * @brief Writes the piece placement field of the FEN notation.
 *
 * Only the first of the six FEN fields is produced.
 *
 * @param[in]  board Board struct
 * @param[out] fen_str String of FEN about board is suggested 128 bytes.
 */
enum FenError fen_format(const Board *board, char *fen_str);

/**
 * @brief create board from fen string
 *
 * @param board Board
 * @param fen fen string
 * @return FenError type
 */
enum FenError fen_parse(Board *board, const char *fen);

/**
 * @brief Converts a piece to its FEN character.
 *
 * @param piece_type  Type of the piece, may be PieceType_EMPTY.
 * @param piece_clr Color of the piece. Ignored for empty squares.
 * @return Uppercase letter for white, lowercase otherwise,
 *         '.' for an empty square, '?' for an unknown piece type.
 */
char fenChar_from_piece(enum PieceType piece_type, enum Color piece_clr);


/**
 * @brief Convert to FEN char to piece type
 *
 * @param str piece character
 * @return piece type * color
 */
int piece_from_fenChar(const char str);

#endif