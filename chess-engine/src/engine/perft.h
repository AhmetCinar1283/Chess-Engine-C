#ifndef ENGINE_PERFT_INCLUDED
#define ENGINE_PERFT_INCLUDED

#include <stdint.h>
#include "engine/board.h"

uint64_t perft(Board *board, int8_t deep);

#endif