#undef NDEBUG

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "engine/fen.h"
#include "engine/game.h"

typedef struct
{
    const char *name;
    const char *fen;
    GameStatus expected;
} StatusCase;

// To test a new position, add a row here.
static const StatusCase status_cases[] = {
    // ongoing
    {"start position",              "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", GameStatus_ONGOING},
    {"check, king can escape",      "4k3/8/8/8/8/8/8/4r1K1 w - - 0 1",                          GameStatus_ONGOING},
    {"check, checker can be taken", "R5k1/1r3ppp/8/8/8/8/8/6K1 b - - 0 1",                      GameStatus_ONGOING},
    {"check, can be blocked",       "R5k1/5ppp/3b4/8/8/8/8/6K1 b - - 0 1",                      GameStatus_ONGOING},

    // checkmate
    {"back rank mate, black",       "R5k1/5ppp/8/8/8/8/8/6K1 b - - 0 1",                        GameStatus_CHECKMATE},
    {"back rank mate, white",       "6k1/8/8/8/8/8/5PPP/r5K1 w - - 0 1",                        GameStatus_CHECKMATE},
    {"fool's mate",                 "rnb1kbnr/pppp1ppp/8/4p3/6Pq/5P2/PPPPP2P/RNBQKBNR w KQkq - 1 3", GameStatus_CHECKMATE},
    {"smothered mate",              "6rk/5Npp/8/8/8/8/8/6K1 b - - 0 1",                         GameStatus_CHECKMATE},

    // stalemate
    {"stalemate, queen",            "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",                           GameStatus_STALEMATE},
    {"stalemate, pawn",             "k7/P7/1K6/8/8/8/8/8 b - - 0 1",                            GameStatus_STALEMATE},

    // fifty move rule
    {"99 halfmoves",                "4k3/8/8/8/8/8/8/R3K3 w - - 99 80",                         GameStatus_ONGOING},
    {"100 halfmoves",               "4k3/8/8/8/8/8/8/R3K3 w - - 100 80",                        GameStatus_DRAW_FIFTY_MOVE_RULE},
    {"101 halfmoves",               "4k3/8/8/8/8/8/8/R3K3 w - - 101 80",                        GameStatus_DRAW_FIFTY_MOVE_RULE},
    {"check at 100 halfmoves",      "4k3/8/8/8/8/8/8/4r1K1 w - - 100 80",                       GameStatus_DRAW_FIFTY_MOVE_RULE},

    // no legal moves wins over the fifty move rule
    {"mate on the 100th halfmove",  "R5k1/5ppp/8/8/8/8/8/6K1 b - - 100 80",                     GameStatus_CHECKMATE},
    {"stalemate at 100 halfmoves",  "7k/5Q2/6K1/8/8/8/8/8 b - - 100 80",                        GameStatus_STALEMATE},
};

static const char *status_name(GameStatus status)
{
    switch (status)
    {
        case GameStatus_ONGOING:              return "ONGOING";
        case GameStatus_CHECKMATE:            return "CHECKMATE";
        case GameStatus_STALEMATE:            return "STALEMATE";
        case GameStatus_DRAW_FIFTY_MOVE_RULE: return "DRAW_FIFTY_MOVE_RULE";
        default:                              return "other";
    }
}

int main(void)
{
    int failures = 0;

    for (size_t i = 0; i < sizeof status_cases / sizeof status_cases[0]; i++)
    {
        const StatusCase *test = &status_cases[i];
        int failures_before = failures;

        Board board;
        enum FenError error = fen_parse(&board, test->fen);
        if (error != FenError_OK)
        {
            fprintf(stderr, "%-32s fen_parse failed (%d) <-- FAIL\n    fen: %s\n",
                    test->name, (int)error, test->fen);
            failures++;
            continue;
        }

        char before[100], after[100];
        fen_format(&board, before);

        GameStatus got = game_status(&board);
        bool ok = got == test->expected;
        fprintf(stderr, "%-32s expected %-20s got %-20s %s\n",
                test->name, status_name(test->expected), status_name(got), ok ? "" : "<-- FAIL");
        if (!ok)
            failures++;

        fen_format(&board, after);
        if (strcmp(before, after) != 0)
        {
            fprintf(stderr, "    board changed: %s\n", after);
            failures++;
        }

        if (failures > failures_before)
            fprintf(stderr, "    fen: %s\n", test->fen);
    }

    fprintf(stderr, "\n%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
