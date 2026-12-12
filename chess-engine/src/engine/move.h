#ifndef CHESS_ENGINE_MOVE_INCLUDED
#define CHESS_ENGINE_MOVE_INCLUDED

#include "engine/board.h"

#include <stdint.h>
#include <stdbool.h>

enum MoveFlags
{
    MoveFlag_MOVE = 0,
    MoveFlag_CAPTURE = 1u << 0,
    MoveFlag_CASTLE = 1u << 1,
    MoveFlag_DOUBLE_PUSH = 1u << 2,
    MoveFlag_EN_PASSANT = 1u << 3,
};

typedef struct Move
{
    int8_t from_square;
    int8_t to_square;

    enum PieceType promotion;
    enum MoveFlags flag;

} Move;

typedef struct Undo
{
    uint16_t halfmove_clock;
    uint16_t fullmove_number;
    uint8_t castling_rights;

    int8_t capture_sq;
    int8_t en_passant_sq;
    enum PieceType capture_piece;
} Undo;

/**
 * @brief make moves on board
 *
 * @param board board struct
 * @param move
 * @param undo
 */
void move_make(Board *board, const Move move, Undo *undo);

/**
 * @brief make moves back
 *
 * @param board board struct
 * @param move move
 * @param undo undo
 */
void unmake_move(Board *board, const Move move, const Undo undo);

/**
 * @brief turn moves to uci string
 *
 * @param move Move type
 * @param out minimum 6 length string "h7h8q" (q for promotion moves)
 * @return out on success, NULL for invalid squares or promotion
 */
char *move_to_uci(Move move, char *out);

#endif