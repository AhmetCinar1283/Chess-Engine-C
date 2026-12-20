#ifndef CHESS_ENGINE_BOARD_INCLUDED
#define CHESS_ENGINE_BOARD_INCLUDED

#include <stdint.h>
#include <stdbool.h>

#define BOARD_W (8)
#define BOARD_H (8)
#define SQUARE_COUNT ((BOARD_W) * (BOARD_H))
#define NO_SQUARE (-1)

#define MOVE_UCI_SIZE 6    // "e7e8q" + '\0'
#define GAME_MAX_MOVES 256

enum PieceType
{
    PieceType_EMPTY = 0,
    PieceType_PAWN = 1,
    PieceType_KNIGHT = 2,
    PieceType_BISHOP = 3,
    PieceType_ROOK = 4,
    PieceType_QUEEN = 5,
    PieceType_KING = 6,
    PieceType_INVALID = PieceType_KING+1,
};
enum Color
{
    Color_NONE = 0,
    Color_WHITE = 1,
    Color_BLACK = -1
};

enum CastleBits
{
    CASTLE_B_OO = 1u << 0,  // 0000 0001 (bit 0)
    CASTLE_B_OOO = 1u << 1, // 0000 0010 (bit 1)
    CASTLE_W_OO = 1u << 2,  // 0000 0100 (bit 2)
    CASTLE_W_OOO = 1u << 3, // 0000 1000 (bit 3)
    CASTLE_ALL = CASTLE_B_OO |
        CASTLE_B_OOO |
        CASTLE_W_OO |
        CASTLE_W_OOO,
};

typedef struct Board
{
    int8_t squares[SQUARE_COUNT];
    enum Color side_to_move;

    uint16_t halfmove_clock;
    uint16_t fullmove_number;

    /* CastleBits */
    uint8_t castling_rights;
    int8_t en_passant_sq;

} Board;

/**
 * @brief Sets up the standard chess starting position.
 *
 * Index 0 is a1, index 7 is h1 and index 63 is h8.
 * All 64 squares are overwritten, including the empty ones.
 *
 * @param[out] board Board to reset in place.
 */
void board_reset(Board *board);

/**
 * @brief Gets the color of an encoded piece.
 *
 * @param piece Signed piece value: positive is white, negative is black.
 * @return The color of the piece, Color_NONE for 0.
 */
enum Color piece_color(int8_t piece);

/**
 * @brief Gets the type of an encoded piece.
 *
 * The value is not validated.
 *
 * @param piece Signed piece value.
 * @return Absolute value of the piece, interpreted as a PieceType.
 */
enum PieceType piece_type(int8_t piece);

/**
 * @brief Turn board location string to index
 *
 * @param loc_str location value "e4", "h3"...
 * @return Index of the square, or NO_SQUARE for invalid input.
 */
int square_from_name(const char *loc_str);

/**
 * @brief Turn board location index to string
 *
 * @param loc_idx location of square index in 1D board
 * @param out_str output buffer of at least 3 bytes
 * @return out_str on success, NULL on invalid input
 */
char *square_to_name(int loc_idx, char *out_str);

/**
 * @brief square helpers
 */
int square_rank(int sq);              // 0..7  (0 = rank 1)
int square_file(int sq);              // 0..7  (0 = file a)
int square_index(int file, int rank); // file + rank * BOARD_W

#endif
