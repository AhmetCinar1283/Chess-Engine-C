#include <stdint.h>

#include "engine/piece_moves.h"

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