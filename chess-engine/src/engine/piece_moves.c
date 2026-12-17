#include <stdint.h>

#include "engine/board.h"
#include "engine/piece_moves.h"

// represent style {d_x, d_y} {delta_file, delta_rank}

const int8_t moverules_of_king[8][2] = {
    {-1, -1},
    {-1, 0},
    {-1, 1},
    {0, -1},
    {0, 1},
    {1, -1},
    {1, 0},
    {1, 1},
};

const int8_t moverules_of_knight[8][2] = {
    {-2, 1},
    {-1, 2},
    {1, 2},
    {2, 1},
    {2, -1},
    {1, -2},
    {-1, -2},
    {-2, -1},
};

const int8_t moverules_of_diagonal[4][2] = {
    {1, 1}, {1, -1}, {-1, -1}, {-1, 1}};

const int8_t moverules_of_straight[4][2] = {
    {1, 0}, {0, -1}, {-1, 0}, {0, 1}};

int8_t sq_to_sq(int8_t from_sq_idx, int8_t delta_file, int8_t delta_rank)
{
    int8_t from_file = square_file(from_sq_idx);
    int8_t from_rank = square_rank(from_sq_idx);

    int8_t to_file = from_file + delta_file;
    int8_t to_rank = from_rank + delta_rank;

    int8_t target_sq_idx = square_index(to_file, to_rank);
    return (to_file >= 0 && to_file < BOARD_W && to_rank >= 0 && to_rank < BOARD_H)
               ? target_sq_idx
               : NO_SQUARE;
}