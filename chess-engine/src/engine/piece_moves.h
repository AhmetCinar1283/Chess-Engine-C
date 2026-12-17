#ifndef CHESS_ENGINE_MOVE_RULES_INCLUDED
#define CHESS_ENGINE_MOVE_RULES_INCLUDED

extern const int8_t moverules_of_king[8][2];
extern const int8_t moverules_of_knight[8][2];

extern const int8_t moverules_of_diagonal[4][2];
extern const int8_t moverules_of_straight[4][2];

/**
 * @brief get target square depends on move rules {delta_file, delta_rank}
 * 
 * @param from_sq_idx
 * @param delta_file
 * @param delta_rank 
 * @return new square depends on delta's
 */
int8_t sq_to_sq(int8_t from_sq_idx, int8_t delta_file, int8_t delta_rank);
#endif