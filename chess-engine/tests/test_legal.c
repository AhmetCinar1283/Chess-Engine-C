#undef NDEBUG

#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "engine/board.h"
#include "engine/fen.h"
#include "engine/movegen.h"

/*
 * Legal move generation: pseudo-legal moves minus the ones that leave
 * the mover's own king attacked, plus the castling attack rules.
 *
 * Expected counts were checked against a reference engine (python-chess).
 * Every case runs even if an earlier one fails, so one run shows all problems.
 */

typedef struct
{
    const char *name;
    const char *fen;
    int expected_count;
    const char *must_have[4];     // NULL ends the list early
    const char *must_not_have[4]; // NULL ends the list early
} LegalCase;

static const LegalCase legal_cases[] = {
    // Pins: a pinned piece may only move along the pin line
    {"pinned bishop can't move",
     "4k3/4r3/8/8/8/8/4B3/4K3 w - - 0 1",
     4,
     {"e1d1", "e1f2", NULL},
     {"e2d3", "e2f3", "e2d1", NULL}},
    {"pinned rook moves along the pin line",
     "4k3/4r3/8/8/8/8/4R3/4K3 w - - 0 1",
     9,
     {"e2e3", "e2e7", NULL},
     {"e2d2", "e2a2", NULL}},
    {"pinned knight can't move",
     "4k3/8/8/8/1b6/8/3N4/4K3 w - - 0 1",
     4,
     {"e1e2", NULL},
     {"d2f3", "d2b3", "d2c4", NULL}},
    {"pinned bishop can't leave the line to give check",
     "8/8/8/8/1b6/8/3B3k/4K3 w - - 0 1",
     6,
     {"d2c3", "d2b4", NULL},
     {"d2f4", "d2e3", NULL}},

    // Check: capture the checker, block, or move the king
    {"check: capture or block",
     "4k3/8/8/8/8/1N6/3PPP2/r3K3 w - - 0 1",
     2,
     {"b3a1", "b3c1", NULL},
     {"d2d4", "b3d4", NULL}},
    {"check: king must move off the rank",
     "4k3/8/8/8/8/8/8/4K2r w - - 0 1",
     3,
     {"e1d2", "e1e2", "e1f2", NULL},
     {"e1d1", "e1f1", NULL}},
    {"double check: only the king moves",
     "6k1/8/8/8/Qb6/8/8/r3K3 w - - 0 1",
     2,
     {"e1e2", "e1f2", NULL},
     {"a4b4", "a4a1", "e1d2", NULL}},
    {"knight fork with check: queen is lost",
     "4k3/8/8/8/8/8/2n5/Q3K3 w - - 0 1",
     5,
     {"e1d1", "e1f2", NULL},
     {"a1a8", "a1b2", NULL}},

    // King safety
    {"king can't step next to the enemy king",
     "8/8/8/3k4/8/3K4/8/8 w - - 0 1",
     5,
     {"d3c3", "d3e3", NULL},
     {"d3c4", "d3d4", "d3e4", NULL}},

    // En passant
    {"en passant: horizontal pin",
     "8/8/8/K2pP2r/8/8/8/7k w - d6 0 1",
     6,
     {"e5e6", NULL},
     {"e5d6", NULL}},
    {"en passant escapes check",
     "8/8/8/2k5/3Pp3/8/8/4K3 b - d3 0 1",
     9,
     {"e4d3", "c5d4", NULL},
     {"e4e3", NULL}},

    // Castling
    {"castling: not out of check",
     "4r1k1/8/8/8/8/8/8/R3K2R w KQ - 0 1",
     4,
     {NULL},
     {"e1g1", "e1c1", NULL}},
    {"castling: not through an attacked square (f1)",
     "5rk1/8/8/8/8/8/8/R3K2R w KQ - 0 1",
     23,
     {"e1c1", NULL},
     {"e1g1", NULL}},
    {"castling: not through an attacked square (d1)",
     "3r2k1/8/8/8/8/8/8/R3K2R w KQ - 0 1",
     23,
     {"e1g1", NULL},
     {"e1c1", NULL}},
    {"castling: not into an attacked square (g1)",
     "1k4r1/8/8/8/8/8/8/R3K2R w KQ - 0 1",
     25,
     {"e1c1", NULL},
     {"e1g1", NULL}},
    {"castling: attacked b1 does not stop O-O-O",
     "1r4k1/8/8/8/8/8/8/R3K2R w KQ - 0 1",
     26,
     {"e1c1", "e1g1", NULL},
     {NULL}},

    // Game end positions: no legal moves
    {"checkmate: back rank",
     "R5k1/5ppp/8/8/8/8/8/6K1 b - - 0 1",
     0,
     {NULL},
     {"g8h8", "g8f8", NULL}},
    {"stalemate",
     "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",
     0,
     {NULL},
     {"h8g8", "h8h7", NULL}},

    // Well-known reference positions (perft depth 1)
    {"start position",
     "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     20,
     {NULL},
     {NULL}},
    {"kiwipete",
     "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
     48,
     {"e1g1", "e1c1", NULL},
     {NULL}},
    {"perft position 3",
     "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
     14,
     {NULL},
     {"b5b6", NULL}},
    {"perft position 4 (in check)",
     "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",
     6,
     {"g1h1", "c4c5", NULL},
     {"a7b8q", NULL}},
    {"perft position 5",
     "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8",
     44,
     {"d7c8q", "e1g1", NULL},
     {NULL}},
};

static const Move *find_move(const MoveList *list, const char *uci)
{
    for (int i = 0; i < list->count; i++)
    {
        char text[MOVE_UCI_SIZE];
        if (move_to_uci(list->moves[i], text) != NULL && strcmp(text, uci) == 0)
            return &list->moves[i];
    }
    return NULL;
}

static int failures = 0;

static void test_legal(void)
{
    size_t case_count = sizeof(legal_cases) / sizeof(legal_cases[0]);
    size_t have_len = sizeof(legal_cases[0].must_have) / sizeof(legal_cases[0].must_have[0]);
    size_t not_len = sizeof(legal_cases[0].must_not_have) / sizeof(legal_cases[0].must_not_have[0]);

    for (size_t case_i = 0; case_i < case_count; case_i++)
    {
        const LegalCase *test = &legal_cases[case_i];
        Board board;
        assert(fen_parse(&board, test->fen) == FenError_OK);

        MoveList list = {0};
        movelist_legal(&board, &list);

        int failures_before = failures;

        bool ok = list.count == test->expected_count;
        fprintf(stderr, "%-50s expected %2d, got %2d %s\n",
                test->name, test->expected_count, list.count, ok ? "" : "<-- FAIL");
        if (!ok)
            failures++;

        for (size_t k = 0; k < have_len && test->must_have[k] != NULL; k++)
        {
            if (find_move(&list, test->must_have[k]) == NULL)
            {
                fprintf(stderr, "    missing move: %s\n", test->must_have[k]);
                failures++;
            }
        }

        for (size_t k = 0; k < not_len && test->must_not_have[k] != NULL; k++)
        {
            if (find_move(&list, test->must_not_have[k]) != NULL)
            {
                fprintf(stderr, "    illegal move allowed: %s\n", test->must_not_have[k]);
                failures++;
            }
        }

        // The filter must leave the board exactly as it was (make/unmake balance).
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

        // Print the FEN of a failing case, ready to paste into a board editor.
        if (failures > failures_before)
            fprintf(stderr, "    fen: %s\n", test->fen);
    }
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_legal();
    fprintf(stderr, "\n%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
