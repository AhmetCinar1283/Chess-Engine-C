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
    int8_t target_sq_idx = from_sq_idx + delta_rank * BOARD_W + delta_file;
    return (target_sq_idx >= 0 || target_sq_idx < SQUARE_COUNT) ? target_sq_idx : NO_SQUARE;
}