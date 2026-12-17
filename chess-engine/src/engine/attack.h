#ifndef CHESS_ENGINE_ATTACK_INCLUDED
#define CHESS_ENGINE_ATTACK_INCLUDED

#include "board.h"

/**
 * @brief check that square on the attack from enemy piece
 * 
 * @param board board
 * @param sq_idx the square which will be checked
 * @param defender_color color !!(VERY IMPORTANT opposite to enemy)!! 
 * @return True/False if is on the attack
 */
bool is_square_attacked(const Board *board, int8_t sq_idx, enum Color defender_color);

/**
 * @brief find square index of king
 * 
 * @param board board entity
 * @param color color which is searched king
 * @return sq_idx of king
 */
int8_t find_king(const Board *board, enum Color color);

/**
 * @brief check if king under the attack
 * 
 * @param board board entity
 * @param color which color's king will be checked
 * @
 */
bool in_check(const Board *board, enum Color color);

#endif