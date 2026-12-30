#ifndef CHESS_ENGINE_FEN_INCLUDED
#define CHESS_ENGINE_FEN_INCLUDED
#include "engine/board.h"

#define MIN_FEN_BUFFER 128

/**
 * Result of fen_parse and fen_format.
 * One code per FEN field, so the caller knows which field is wrong.
 */
enum FenError
{
    FenError_OK = 0,
    FenError_NULL_ARG,   // board or string pointer is NULL
    FenError_PLACEMENT,  // field 1: bad piece letter, rank length or rank count
    FenError_SIDE,       // field 2: not 'w' or 'b'
    FenError_CASTLING,   // field 3: not '-' or letters from "KQkq"
    FenError_EN_PASSANT, // field 4: not '-' or a valid square
    FenError_COUNTERS,   // fields 5-6: not a number, too large, or fullmove 0
    FenError_FIELDS,     // missing space, missing field or extra text at the end
    FenError_POSITIONAL  // impossible position in legaly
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
char fen_char_from_piece(enum PieceType piece_type, enum Color piece_clr);


/**
 * @brief Convert to FEN char to piece type
 *
 * @param str piece character
 * @return piece type * color
 */
int fen_piece_from_char(const char str);

#endif