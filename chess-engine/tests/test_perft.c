#undef NDEBUG

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "engine/board.h"
#include "engine/fen.h"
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
            unmake_move(board, legal_moves.moves[i], undo);
        }
        return total;
    }
}

typedef struct
{
    const char *name;
    const char *fen;
    int8_t depth;
    uint64_t expected;
    bool deep; // slow: runs only with "test_perft deep"
} PerftCase;

#define START "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define KIWIPETE "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"
#define POS3 "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"
#define POS4 "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1"
#define POS4_B "r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1"
#define POS5 "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8"
#define POS6 "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10"

// Known numbers: https://www.chessprogramming.org/Perft_Results
// To test a new position, add rows here.
static const PerftCase perft_cases[] = {
    {"start", START, 1, 20, false},
    {"start", START, 2, 400, false},
    {"start", START, 3, 8902, false},
    {"start", START, 4, 197281, false},
    {"start", START, 5, 4865609, true},
    {"start", START, 6, 119060324, true},

    // castling, en passant, pins, promotions all early
    {"kiwipete", KIWIPETE, 1, 48, false},
    {"kiwipete", KIWIPETE, 2, 2039, false},
    {"kiwipete", KIWIPETE, 3, 97862, false},
    {"kiwipete", KIWIPETE, 4, 4085603, true},
    {"kiwipete", KIWIPETE, 5, 193690690, true},

    // endgame, en passant with horizontal pin
    {"pos3", POS3, 1, 14, false},
    {"pos3", POS3, 2, 191, false},
    {"pos3", POS3, 3, 2812, false},
    {"pos3", POS3, 4, 43238, false},
    {"pos3", POS3, 5, 674624, true},
    {"pos3", POS3, 6, 11030083, true},

    // promotions, side to move in check
    {"pos4", POS4, 1, 6, false},
    {"pos4", POS4, 2, 264, false},
    {"pos4", POS4, 3, 9467, false},
    {"pos4", POS4, 4, 422333, true},
    {"pos4", POS4, 5, 15833292, true},

    // pos4 with colors swapped: same numbers, black's code paths
    {"pos4 mirrored", POS4_B, 1, 6, false},
    {"pos4 mirrored", POS4_B, 2, 264, false},
    {"pos4 mirrored", POS4_B, 3, 9467, false},
    {"pos4 mirrored", POS4_B, 4, 422333, true},

    // capture promotions, castling rights
    {"pos5", POS5, 1, 44, false},
    {"pos5", POS5, 2, 1486, false},
    {"pos5", POS5, 3, 62379, false},
    {"pos5", POS5, 4, 2103487, true},

    // normal middlegame
    {"pos6", POS6, 1, 46, false},
    {"pos6", POS6, 2, 2079, false},
    {"pos6", POS6, 3, 89890, false},
    {"pos6", POS6, 4, 3894594, true},
};

int main(int argc, char **argv)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    bool run_deep = argc > 1 && strcmp(argv[1], "deep") == 0;
    int failures = 0;
    uint64_t total_nodes = 0;
    double total_seconds = 0;

    for (size_t i = 0; i < sizeof perft_cases / sizeof perft_cases[0]; i++)
    {
        const PerftCase *test = &perft_cases[i];
        if (test->deep && !run_deep)
            continue;

        Board board;
        assert(fen_parse(&board, test->fen) == FenError_OK);

        clock_t start = clock();
        uint64_t got = perft(&board, test->depth);
        double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;
        total_nodes += got;
        total_seconds += seconds;

        bool ok = got == test->expected;
        fprintf(stderr, "%-16s depth %d  expected %10llu  got %10llu  %7.2fs %s\n",
                test->name, test->depth,
                (unsigned long long)test->expected, (unsigned long long)got,
                seconds, ok ? "" : "<-- FAIL");
        if (!ok)
        {
            failures++;
            fprintf(stderr, "    fen: %s\n", test->fen);
        }

        // perft must leave the board as it found it
        char before[100], after[100];
        Board original;
        assert(fen_parse(&original, test->fen) == FenError_OK);
        fen_format(&original, before);
        fen_format(&board, after);
        if (strcmp(before, after) != 0)
        {
            fprintf(stderr, "    board changed: %s\n", after);
            failures++;
        }
    }

    if (total_seconds > 0)
        fprintf(stderr, "\n%llu nodes in %.2fs, %.0f nodes/s\n",
                (unsigned long long)total_nodes, total_seconds, total_nodes / total_seconds);
    fprintf(stderr, "%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
