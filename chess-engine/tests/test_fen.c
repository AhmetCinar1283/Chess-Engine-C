#undef NDEBUG

#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "engine/board.h"
#include "engine/fen.h"

static const char *fen_tests[4] = {
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
    "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1",
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
    "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
};

int main(void)
{
    char test_fen[128];
    size_t test_count = sizeof(fen_tests) / sizeof(fen_tests[0]);

    for (size_t i = 0; i < test_count; i++)
    {
        Board board = {0};
        enum FenError parse_result = fen_parse(&board, fen_tests[i]);
        assert(parse_result == FenError_OK);

        // fen_format imzanız boyut parametresi alıyorsa:
        // enum FenError format_result = fen_format(&board, test_fen, sizeof(test_fen));
        enum FenError format_result = fen_format(&board, test_fen);
        assert(format_result == FenError_OK);

        printf("i: %zu", i);
        printf("fen_tests[i]:   \"%s\"\n", fen_tests[i]);
        printf("test_fen:       \"%s\"\n", test_fen);
        assert(strcmp(fen_tests[i], test_fen) == 0);
    }

    return 0;
}