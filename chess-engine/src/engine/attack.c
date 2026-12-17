#include "engine/attack.h"
#include "engine/piece_moves.h"

bool is_square_attacked(const Board *board, int8_t sq_idx, enum Color color)
{
    int8_t enemy_color = color * -1;
    // 1. check arround (for king and pawn)
    for (int8_t i = 0; i < sizeof(moverules_of_king) / sizeof(moverules_of_king[0]); i++)
    {
        int8_t delta_file = moverules_of_king[i][0];
        int8_t delta_rank = moverules_of_king[i][1];
        int8_t check_sq_idx = sq_to_sq(sq_idx,
                                       delta_file,
                                       delta_rank);

        if (check_sq_idx != NO_SQUARE)
        {
            int8_t check_sq = board->squares[check_sq_idx];
            if ((
                    piece_color(check_sq) == enemy_color) &&
                piece_type(check_sq) == PieceType_KING)
            {
                return true;
            }
            if ((enemy_color == Color_WHITE && delta_rank == -1 && delta_file != 0) ||
                (enemy_color == Color_BLACK && (delta_rank == 1 && delta_file != 0)))
            {
                return true;
            }
        }
    }

    // 2. check L moves (for knight)
    for (int8_t i = 0; i < sizeof(moverules_of_knight) / sizeof(moverules_of_knight[0]); i++)
    {
        int8_t delta_file = moverules_of_knight[i][0];
        int8_t delta_rank = moverules_of_knight[i][1];
        int8_t check_sq_idx = sq_to_sq(sq_idx,
                                       delta_file,
                                       delta_rank);

        if (check_sq_idx != NO_SQUARE)
        {
            int8_t check_sq = board->squares[check_sq_idx];
            if (piece_color(check_sq) == enemy_color &&
                piece_type(check_sq) == PieceType_KNIGHT)
            {
                return true;
            }
        }
    }

    // 3. check straight lines and diagonals (rook, queen, bishop)
    for (int8_t j = 0; j < 2; j++)
    {
        const int8_t (*rules)[2] = (j == 0) ? moverules_of_straight : moverules_of_diagonal;
        int8_t rule_count = 4;

        for (int8_t i = 0; i < rule_count; i++)
        {
            int8_t delta_file = rules[i][0];
            int8_t delta_rank = rules[i][1];
            int8_t check_sq_idx = sq_to_sq(sq_idx, delta_file, delta_rank);

            while (check_sq_idx != NO_SQUARE)
            {
                int8_t check_sq = board->squares[check_sq_idx];

                if (check_sq != PieceType_EMPTY)
                {
                    if (piece_color(check_sq) != enemy_color)
                    {
                        break;
                    }

                    int8_t pt = piece_type(check_sq);
                    bool matches = (j == 0)
                                       ? (pt == PieceType_ROOK || pt == PieceType_QUEEN)
                                       : (pt == PieceType_BISHOP || pt == PieceType_QUEEN);

                    if (matches)
                    {
                        return true;
                    }
                    break;
                }

                check_sq_idx = sq_to_sq(check_sq_idx, delta_file, delta_rank);
            }
        }
    }
}

int8_t find_king(const Board *board, enum Color color)
{
    /**
     * for square_idx, square_piece in board.squares:
     *      square_piece == PieceType_KING and Color == color
     *      return square_idx
     */
    for (int8_t i = 0; i < SQUARE_COUNT; i++)
    {
        int8_t current_sq = board->squares[i];
        if (piece_type(current_sq) == PieceType_KING &&
            piece_color(current_sq) == color)
        {
            return i;
        }
    }
    return NO_SQUARE;
}

bool in_check(const Board *board, enum Color color)
{
    /**
     * 1. find king
     * king_sq_idx = find_king(board, color)
     *
     * 2. check if it is under attack
     * is_check = is_square_is_attacked(king_sq_idx, color * -1)
     *
     * return is_check
     */
    int8_t kingWhite_sq_idx = find_king(board, Color_WHITE);
    int8_t kingBlack_sq_idx = find_king(board, Color_BLACK);

    bool is_check = (is_square_attacked(board,
                                        kingWhite_sq_idx,
                                        Color_WHITE) ||
                     is_square_attacked(board,
                                        kingBlack_sq_idx,
                                        Color_BLACK));
}