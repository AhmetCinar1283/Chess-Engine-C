#include "engine/perft.h"
#include "engine/movegen.h"

uint64_t perft(Board *board, int8_t deep)
{
    MoveList legal_moves = {.count = 0};
    movelist_legal(board, &legal_moves);

    if (deep == 1 || legal_moves.count == 0)
        return legal_moves.count;
    else
    {
        uint64_t total = 0;
        Undo undo;
        for (int i = 0; i < legal_moves.count; i++)
        {
            move_make(board, legal_moves.moves[i], &undo);
            total += perft(board, deep - 1);
            move_unmake(board, legal_moves.moves[i], undo);
        }
        return total;
    }
}