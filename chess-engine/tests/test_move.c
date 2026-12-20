#undef NDEBUG

#include "engine/move.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

int main(void)
{

    int test_count = 3;

    // move_to_uci
    Move move1 = {
        .from_square = square_from_name("c3"),
        .to_square = square_from_name("g8"),
        .promotion = PieceType_QUEEN,
    };

    Move move2 = {
        .from_square = square_from_name("e4"),
        .to_square = square_from_name("d5"),
    };

    Move move3 = {
        .from_square = square_from_name("a1"),
        .to_square = square_from_name("h8"),
        .promotion = PieceType_KNIGHT,
    };

    Move moves[3] = {move1, move2, move3};
    char answers[3][MOVE_UCI_SIZE] = {"c3g8q", "e4d5", "a1h8n"};

    for (int i = 0; i < test_count; i++)
    {
        char uci[MOVE_UCI_SIZE] = {0};
        move_to_uci(moves[i], uci);

        assert(strcmp(uci, answers[i]) == 0);
    }

    move1.promotion = PieceType_KING;
    char uci[MOVE_UCI_SIZE] = {0};
    move_to_uci(move1, uci);

    return 0;
}