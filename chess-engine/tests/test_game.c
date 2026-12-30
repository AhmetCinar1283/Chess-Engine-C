#undef NDEBUG

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "engine/game.h"
#include "engine/fen.h"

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

typedef struct
{
    const char *name;
    const char *fen;
    const char *first_move;    // played before the tested move, or NULL
    const char *move;          // the tested move
    enum GameError expected;
    GameStatus status;         // after the tested move
    const char *fen_after;     // NULL: the board must not change
} MoveCase;

static const MoveCase move_cases[] = {
    // legal moves
    {"legal pawn move", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e2e4", GameError_OK, GameStatus_ONGOING,
     "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1"},
    {"black replies", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     "e2e4", "c7c5", GameError_OK, GameStatus_ONGOING,
     "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2"},
    {"castle short", "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1",
     NULL, "e1g1", GameError_OK, GameStatus_ONGOING,
     "r3k2r/8/8/8/8/8/8/R4RK1 b kq - 1 1"},
    {"en passant", "4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1",
     NULL, "e5d6", GameError_OK, GameStatus_ONGOING,
     "4k3/8/3P4/8/8/8/8/4K3 b - - 0 1"},

    // illegal moves: the board must not change
    {"pawn three squares", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e2e5", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"opponent's piece", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e7e5", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"empty from square", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e4e5", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"pinned bishop", "4r2k/8/8/8/8/8/4B3/4K3 w - - 0 1",
     NULL, "e2d3", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"ignores check", "4r2k/8/8/8/8/8/P7/4K3 w - - 0 1",
     NULL, "a2a3", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},

    // garbage strings
    {"letters", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "zz", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"empty string", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"extra character", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e2e4x", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"uppercase", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "E2E4", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"space inside", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e2 e4", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},

    // promotion
    {"promote to queen", "8/4P2k/8/8/8/8/8/4K3 w - - 0 1",
     NULL, "e7e8q", GameError_OK, GameStatus_ONGOING,
     "4Q3/7k/8/8/8/8/8/4K3 b - - 0 1"},
    {"promote to knight", "8/4P2k/8/8/8/8/8/4K3 w - - 0 1",
     NULL, "e7e8n", GameError_OK, GameStatus_ONGOING,
     "4N3/7k/8/8/8/8/8/4K3 b - - 0 1"},
    {"promotion letter missing", "8/4P2k/8/8/8/8/8/4K3 w - - 0 1",
     NULL, "e7e8", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"uppercase promotion letter", "8/4P2k/8/8/8/8/8/4K3 w - - 0 1",
     NULL, "e7e8Q", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"promotion to king", "8/4P2k/8/8/8/8/8/4K3 w - - 0 1",
     NULL, "e7e8k", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},
    {"letter on a normal move", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     NULL, "e2e4q", GameError_BAD_MOVE, GameStatus_ONGOING,
     NULL},

    // game end
    {"mating move", "6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1",
     NULL, "a1a8", GameError_OK, GameStatus_CHECKMATE,
     "R5k1/5ppp/8/8/8/8/8/6K1 b - - 1 1"},
    {"move after mate", "6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1",
     "a1a8", "g8f8", GameError_GAME_OVER, GameStatus_CHECKMATE,
     NULL},
    {"stalemating move", "7k/8/4Q1K1/8/8/8/8/8 w - - 0 1",
     NULL, "e6f7", GameError_OK, GameStatus_STALEMATE,
     "7k/5Q2/6K1/8/8/8/8/8 b - - 1 1"},
    {"move reaches fifty move rule", "4k3/8/8/8/8/8/8/R3K3 w - - 99 80",
     NULL, "a1a2", GameError_OK, GameStatus_DRAW_FIFTY_MOVE_RULE,
     "4k3/8/8/8/8/8/R7/4K3 b - - 100 80"},
    {"move after fifty move draw", "4k3/8/8/8/8/8/8/R3K3 w - - 100 80",
     NULL, "a1a2", GameError_GAME_OVER, GameStatus_DRAW_FIFTY_MOVE_RULE,
     NULL},
};

static int failures = 0;

static void check(bool ok, const char *what)
{
    fprintf(stderr, "%-50s %s\n", what, ok ? "" : "<-- FAIL");
    if (!ok)
        failures++;
}

static void test_moves(void)
{
    fprintf(stderr, "\n--- game_make_move ---\n");
    for (size_t i = 0; i < sizeof move_cases / sizeof move_cases[0]; i++)
    {
        const MoveCase *test = &move_cases[i];

        Game game;
        game_reset(&game);
        assert(game_load_fen(&game, test->fen) == GameError_OK);
        if (test->first_move != NULL)
            assert(game_make_move(&game, test->first_move) == GameError_OK);

        char before[MIN_FEN_BUFFER] = "", after[MIN_FEN_BUFFER] = "";
        assert(game_get_fen(&game, before, sizeof before) == GameError_OK);

        enum GameError got = game_make_move(&game, test->move);
        GameStatus status = game_get_status(&game);
        assert(game_get_fen(&game, after, sizeof after) == GameError_OK);

        const char *wanted_fen = test->fen_after != NULL ? test->fen_after : before;
        bool ok = got == test->expected && status == test->status && strcmp(after, wanted_fen) == 0;
        check(ok, test->name);
        if (!ok)
            fprintf(stderr, "    move \"%s\": error %d (expected %d), status %s (expected %s)\n"
                            "    fen:    %s\n    wanted: %s\n",
                    test->move, (int)got, (int)test->expected,
                    status_name(status), status_name(test->status), after, wanted_fen);
    }
}

static void test_other_functions(void)
{
    fprintf(stderr, "\n--- other API functions ---\n");
    Game game;
    char fen[MIN_FEN_BUFFER] = "", out[MIN_FEN_BUFFER];

    game_reset(&game);
    check(game_get_fen(&game, fen, sizeof fen) == GameError_OK &&
          strcmp(fen, status_cases[0].fen) == 0, "reset gives the start position");
    size_t len = strlen(fen);

    check(game_get_fen(&game, out, len + 1) == GameError_OK && strcmp(out, fen) == 0,
          "get_fen: buffer fits exactly");

    memset(out, 'x', sizeof out);
    check(game_get_fen(&game, out, len) == GameError_BUFFER_TOO_SMALL && out[0] == 'x',
          "get_fen: one byte short, nothing written");
    check(game_get_fen(&game, out, 0) == GameError_BUFFER_TOO_SMALL && out[0] == 'x',
          "get_fen: size 0, nothing written");

    check(game_load_fen(&game, "not a fen") == GameError_BAD_FEN, "load_fen: bad string");
    check(game_get_fen(&game, out, sizeof out) == GameError_OK && strcmp(out, fen) == 0 &&
          game_get_status(&game) == GameStatus_ONGOING, "load_fen: failed load keeps the old game");


    assert(game_load_fen(&game, "R5k1/5ppp/8/8/8/8/8/6K1 b - - 0 1") == GameError_OK);
    game_reset(&game);
    check(game_get_status(&game) == GameStatus_ONGOING, "reset after mate is ongoing");

    check(game_reset(NULL) == GameError_NULL_ARG, "NULL: reset");
    check(game_load_fen(NULL, fen) == GameError_NULL_ARG, "NULL: load_fen game");
    check(game_load_fen(&game, NULL) == GameError_NULL_ARG, "NULL: load_fen string");
    check(game_make_move(NULL, "e2e4") == GameError_NULL_ARG, "NULL: make_move game");
    check(game_make_move(&game, NULL) == GameError_NULL_ARG, "NULL: make_move string");
    check(game_get_fen(NULL, out, sizeof out) == GameError_NULL_ARG, "NULL: get_fen game");
    check(game_get_fen(&game, NULL, sizeof out) == GameError_NULL_ARG, "NULL: get_fen buffer");
    check(game_get_status(NULL) == GameStatus_INVALID, "NULL: get_status");
}

static void test_status(void)
{
    fprintf(stderr, "--- game_get_status ---\n");
    for (size_t i = 0; i < sizeof status_cases / sizeof status_cases[0]; i++)
    {
        const StatusCase *test = &status_cases[i];
        int failures_before = failures;

        Game game;
        game_reset(&game);
        enum GameError error = game_load_fen(&game, test->fen);
        if (error != GameError_OK)
        {
            fprintf(stderr, "%-32s game_load_fen failed (%d) <-- FAIL\n    fen: %s\n",
                    test->name, (int)error, test->fen);
            failures++;
            continue;
        }

        GameStatus got = game_get_status(&game);
        bool ok = got == test->expected;
        fprintf(stderr, "%-32s expected %-20s got %-20s %s\n",
                test->name, status_name(test->expected), status_name(got), ok ? "" : "<-- FAIL");
        if (!ok)
            failures++;

        if (failures > failures_before)
            fprintf(stderr, "    fen: %s\n", test->fen);
    }
}

static bool has_move(char (*moves)[MOVE_UCI_SIZE], int count, const char *move)
{
    for (int i = 0; i < count; i++)
        if (strcmp(moves[i], move) == 0)
            return true;
    return false;
}

static void test_get_moves(void)
{
    fprintf(stderr, "\n--- game_get_moves ---\n");
    Game game;
    char moves[256][MOVE_UCI_SIZE];
    int count = -1;

    game_reset(&game);
    check(game_get_moves(&game, moves, 256, &count) == GameError_OK && count == 20,
          "20 moves at the start");
    check(has_move(moves, count, "e2e4") && has_move(moves, count, "g1f3") &&
          !has_move(moves, count, "e2e5"), "start moves are uci strings");

    memset(moves, 'x', sizeof moves);
    check(game_get_moves(&game, moves, 20, &count) == GameError_OK && count == 20 &&
          moves[20][0] == 'x', "capacity fits exactly, no extra row written");

    memset(moves, 'x', sizeof moves);
    count = -1;
    check(game_get_moves(&game, moves, 19, &count) == GameError_BUFFER_TOO_SMALL &&
          moves[0][0] == 'x' && count == 20,
          "one row short: nothing written, count tells the need");
    check(game_get_moves(&game, moves, 0, &count) == GameError_BUFFER_TOO_SMALL &&
          moves[0][0] == 'x', "capacity 0: nothing written");

    assert(game_load_fen(&game, "8/4P2k/8/8/8/8/8/4K3 w - - 0 1") == GameError_OK);
    check(game_get_moves(&game, moves, 256, &count) == GameError_OK &&
          has_move(moves, count, "e7e8q") && has_move(moves, count, "e7e8r") &&
          has_move(moves, count, "e7e8b") && has_move(moves, count, "e7e8n") &&
          !has_move(moves, count, "e7e8"), "promotion moves carry the letter");

    assert(game_load_fen(&game, "R5k1/5ppp/8/8/8/8/8/6K1 b - - 0 1") == GameError_OK);
    count = -1;
    check(game_get_moves(&game, moves, 256, &count) == GameError_OK && count == 0,
          "no moves when mated");

    check(game_get_moves(NULL, moves, 256, &count) == GameError_NULL_ARG, "NULL: get_moves game");
    check(game_get_moves(&game, NULL, 256, &count) == GameError_NULL_ARG, "NULL: get_moves buffer");
    check(game_get_moves(&game, moves, 256, NULL) == GameError_NULL_ARG, "NULL: get_moves count");
}

// Every GameError value. When you add one to game.h, add it here too.
static const enum GameError all_errors[] = {
    GameError_OK,
    GameError_BAD_FEN,
    GameError_BAD_MOVE,
    GameError_UNEXPECTED_ERROR,
    GameError_GAME_OVER,
    GameError_BUFFER_TOO_SMALL,
    GameError_NULL_ARG,
};

static void test_error_str(void)
{
    fprintf(stderr, "\n--- game_error_str ---\n");
    const size_t n = sizeof all_errors / sizeof all_errors[0];

    for (size_t i = 0; i < n; i++)
    {
        const char *text = game_error_str(all_errors[i]);
        char what[64];
        snprintf(what, sizeof what, "error %d has a message", (int)all_errors[i]);
        check(text != NULL && text[0] != '\0', what);
    }

    // Two codes with the same text would make them look alike to the player.
    bool all_different = true;
    for (size_t i = 0; i < n; i++)
        for (size_t j = i + 1; j < n; j++)
        {
            const char *a = game_error_str(all_errors[i]);
            const char *b = game_error_str(all_errors[j]);
            if (a != NULL && b != NULL && strcmp(a, b) == 0)
                all_different = false;
        }
    check(all_different, "every error has its own message");

    // An enum variable can hold any int (a bug, a corrupted value): still a message.
    const char *unknown = game_error_str((enum GameError)99);
    check(unknown != NULL && unknown[0] != '\0', "value outside the enum has a message");
}

int main(void)
{
    test_status();
    test_moves();
    test_other_functions();
    test_get_moves();
    test_error_str();

    fprintf(stderr, "\n%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
