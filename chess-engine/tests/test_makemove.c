#undef NDEBUG

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "engine/board.h"
#include "engine/fen.h"
#include "engine/move.h"
#include "engine/movegen.h"

/*
 * move_make / move_unmake, in three layers:
 *
 *   1. make_cases: FEN + move -> the exact FEN expected after the move.
 *      Proves move_make is CORRECT. One or more rows per column of move.md.
 *   2. Round trip: in every test position, every pseudo-legal move, and
 *      every reply to it, is made and unmade. The board must come back
 *      exactly. Proves move_unmake is COMPLETE.
 *   3. Random walk: a long fixed-seed game, then every move is taken back
 *      one by one. Catches bugs that only show up after several moves
 *      (e.g. an en passant square left over from an earlier move).
 *
 * Boards are compared through fen_format, not memcmp: a struct can have
 * padding bytes with any value, and FEN holds every field of Board.
 */

static int failures = 0;

// ---------------------------------------------------------------- helpers

// Finds the generated move with this UCI text. False if movegen does not make it.
static bool find_move(const Board *board, const char *uci, Move *out)
{
    MoveList list;
    movelist_pseudo(board, &list);

    for (int i = 0; i < list.count; i++)
    {
        char text[MOVE_UCI_SIZE];
        if (move_to_uci(list.moves[i], text) != NULL && strcmp(text, uci) == 0)
        {
            *out = list.moves[i];
            return true;
        }
    }
    return false;
}

static void board_to_fen(const Board *board, char *out)
{
    if (fen_format(board, out) != FenError_OK)
        strcpy(out, "<fen_format failed>");
}

static bool load(Board *board, const char *name, const char *fen)
{
    if (fen_parse(board, fen) != FenError_OK)
    {
        printf("%-40s fen_parse failed <-- FAIL (bad test FEN)\n    fen: %s\n", name, fen);
        failures++;
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- 1. make cases

typedef struct
{
    const char *name;
    const char *fen;
    const char *move;
    const char *expected; // FEN after the move
} MakeCase;

static const MakeCase make_cases[] = {
    // MOVE
    {"quiet knight move",
     "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", "g1f3",
     "rnbqkbnr/pppppppp/8/8/8/5N2/PPPPPPPP/RNBQKB1R b KQkq - 1 1"},
    {"black quiet move, fullmove +1",
     "rnbqkbnr/pppppppp/8/8/8/5N2/PPPPPPPP/RNBQKB1R b KQkq - 1 1", "b8c6",
     "r1bqkbnr/pppppppp/2n5/8/8/5N2/PPPPPPPP/RNBQKB1R w KQkq - 2 2"},
    {"single pawn push resets halfmove",
     "4k3/8/8/8/8/8/4P3/4K3 w - - 7 20", "e2e3",
     "4k3/8/8/8/8/4P3/8/4K3 b - - 0 20"},

    // DOUBLE PUSH
    {"white double push sets e3",
     "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", "e2e4",
     "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1"},
    {"black double push sets e6",
     "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1", "e7e5",
     "rnbqkbnr/pppp1ppp/8/4p3/4P3/8/PPPP1PPP/RNBQKBNR w KQkq e6 0 2"},

    // CAPTURE
    {"pawn captures pawn",
     "4k3/8/8/3p4/4P3/8/8/4K3 w - - 5 10", "e4d5",
     "4k3/8/8/3P4/8/8/8/4K3 b - - 0 10"},

    // EN PASSANT
    {"white en passant",
     "4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1", "e5d6",
     "4k3/8/3P4/8/8/8/8/4K3 b - - 0 1"},
    {"black en passant",
     "4k3/8/8/8/3pP3/8/8/4K3 b - e3 0 1", "d4e3",
     "4k3/8/8/8/8/4p3/8/4K3 w - - 0 2"},
    {"other move clears en passant square",
     "4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1", "e1d1",
     "4k3/8/8/3pP3/8/8/8/3K4 b - - 1 1"},

    // CASTLE
    {"white O-O",
     "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "e1g1",
     "r3k2r/8/8/8/8/8/8/R4RK1 b kq - 1 1"},
    {"white O-O-O",
     "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "e1c1",
     "r3k2r/8/8/8/8/8/8/2KR3R b kq - 1 1"},
    {"black O-O",
     "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1", "e8g8",
     "r4rk1/8/8/8/8/8/8/R3K2R w KQ - 1 2"},
    {"black O-O-O",
     "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1", "e8c8",
     "2kr3r/8/8/8/8/8/8/R3K2R w KQ - 1 2"},

    // Castling rights
    {"king move loses both rights",
     "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "e1f1",
     "r3k2r/8/8/8/8/8/8/R4K1R b kq - 1 1"},
    {"a1 rook move loses Q",
     "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "a1b1",
     "r3k2r/8/8/8/8/8/8/1R2K2R b Kkq - 1 1"},
    {"h1 rook move loses K",
     "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "h1g1",
     "r3k2r/8/8/8/8/8/8/R3K1R1 b Qkq - 1 1"},
    {"rook takes rook h1xh8, both lose O-O",
     "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "h1h8",
     "r3k2R/8/8/8/8/8/8/R3K3 b Qq - 0 1"},
    {"black rook takes a1, both lose O-O-O",
     "r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1", "a8a1",
     "4k2r/8/8/8/8/8/8/r3K2R w Kk - 0 2"},

    // Promotion
    {"promotion to queen",
     "8/4P3/8/8/8/8/8/4K2k w - - 3 40", "e7e8q",
     "4Q3/8/8/8/8/8/8/4K2k b - - 0 40"},
    {"promotion to knight",
     "8/4P3/8/8/8/8/8/4K2k w - - 3 40", "e7e8n",
     "4N3/8/8/8/8/8/8/4K2k b - - 0 40"},
    {"black underpromotion to rook",
     "4k3/8/8/8/8/8/3p4/K7 b - - 0 1", "d2d1r",
     "4k3/8/8/8/8/8/8/K2r4 w - - 0 2"},
    {"black promotion captures a1 rook, loses Q",
     "4k3/8/8/8/8/8/1p6/R3K3 b Q - 0 30", "b2a1q",
     "4k3/8/8/8/8/8/8/q3K3 w - - 0 31"},
};

static void test_make_cases(void)
{
    int n = (int)(sizeof make_cases / sizeof make_cases[0]);
    for (int i = 0; i < n; i++)
    {
        const MakeCase *c = &make_cases[i];
        Board board;
        if (!load(&board, c->name, c->fen))
            continue;

        Move move;
        if (!find_move(&board, c->move, &move))
        {
            printf("%-40s %s not generated <-- FAIL\n    fen: %s\n", c->name, c->move, c->fen);
            failures++;
            continue;
        }

        Undo undo;
        move_make(&board, move, &undo);

        char got[MIN_FEN_BUFFER];
        board_to_fen(&board, got);
        if (strcmp(got, c->expected) != 0)
        {
            printf("%-40s %s <-- FAIL\n    fen:      %s\n    expected: %s\n    got:      %s\n",
                   c->name, c->move, c->fen, c->expected, got);
            failures++;
            continue;
        }
        printf("%-40s %s ok\n", c->name, c->move);
    }
}

// ---------------------------------------------------------------- 2. round trip

// Extra positions with many kinds of moves at once.
static const char *round_trip_fens[] = {
    // "Kiwipete": castling both sides, captures, pins, en passant chances
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R b KQkq - 0 1",
    // Promotions and captures with promotion for both sides
    "n1n5/PPPk4/8/8/8/8/4Kppp/5N1N w - - 0 1",
    "n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - - 0 1",
    // En passant available right now
    "rnbqkbnr/ppp1p1pp/8/3pPp2/8/8/PPPP1PPP/RNBQKBNR w KQkq f6 0 3",
};

// Makes and unmakes every move; with depth 2 also every reply in between.
// Prints the first difference found under this position and returns.
static bool round_trip(Board *board, int depth, const char *path)
{
    char before[MIN_FEN_BUFFER];
    board_to_fen(board, before);

    MoveList list;
    movelist_pseudo(board, &list);

    for (int i = 0; i < list.count; i++)
    {
        Move move = list.moves[i];
        char uci[MOVE_UCI_SIZE];
        move_to_uci(move, uci);

        char new_path[64];
        snprintf(new_path, sizeof new_path, "%s %s", path, uci);

        Undo undo;
        move_make(board, move, &undo);
        if (depth > 1 && !round_trip(board, depth - 1, new_path))
            return false;
        move_unmake(board, move, undo);

        char after[MIN_FEN_BUFFER];
        board_to_fen(board, after);
        if (strcmp(before, after) != 0)
        {
            printf("    moves:  %s\n    before: %s\n    after:  %s\n", new_path, before, after);
            return false;
        }
    }
    return true;
}

static void test_round_trip(void)
{
    int n_make = (int)(sizeof make_cases / sizeof make_cases[0]);
    int n_extra = (int)(sizeof round_trip_fens / sizeof round_trip_fens[0]);

    for (int i = 0; i < n_make + n_extra; i++)
    {
        const char *name = i < n_make ? make_cases[i].name : "round trip position";
        const char *fen = i < n_make ? make_cases[i].fen : round_trip_fens[i - n_make];

        Board board;
        if (!load(&board, name, fen))
            continue;

        if (round_trip(&board, 2, ""))
        {
            printf("%-40s round trip ok\n", name);
        }
        else
        {
            printf("%-40s round trip <-- FAIL\n    fen:    %s\n", name, fen);
            failures++;
        }
    }
}

// ---------------------------------------------------------------- 3. random walk

#define WALK_PLIES 400

// Small fixed-seed random generator: the same "random" game every run.
static unsigned int rng_state;
static unsigned int rng_next(void)
{
    rng_state = rng_state * 1103515245u + 12345u;
    return (rng_state >> 16) & 0x7FFF;
}

static void random_walk(const char *name, const char *fen, unsigned int seed)
{
    static Move moves[WALK_PLIES];
    static Undo undos[WALK_PLIES];
    static char fens[WALK_PLIES + 1][MIN_FEN_BUFFER];

    Board board;
    if (!load(&board, name, fen))
        return;

    rng_state = seed;
    int plies = 0;
    board_to_fen(&board, fens[0]);

    while (plies < WALK_PLIES)
    {
        MoveList list;
        movelist_pseudo(&board, &list);
        if (list.count == 0)
            break;

        moves[plies] = list.moves[rng_next() % (unsigned int)list.count];
        move_make(&board, moves[plies], &undos[plies]);
        plies++;
        board_to_fen(&board, fens[plies]);
    }

    // Take everything back; after each unmake the board must match the saved FEN.
    for (int p = plies - 1; p >= 0; p--)
    {
        move_unmake(&board, moves[p], undos[p]);

        char got[MIN_FEN_BUFFER];
        board_to_fen(&board, got);
        if (strcmp(got, fens[p]) != 0)
        {
            char uci[MOVE_UCI_SIZE];
            move_to_uci(moves[p], uci);
            printf("%-40s unmake of ply %d (%s) <-- FAIL\n    before move: %s\n    after move:  %s\n    got back:    %s\n",
                   name, p + 1, uci, fens[p], fens[p + 1], got);
            failures++;
            return;
        }
    }
    printf("%-40s %d plies ok\n", name, plies);
}

static void test_random_walk(void)
{
    const char *start = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    const char *kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";

    random_walk("random walk, start, seed 1", start, 1);
    random_walk("random walk, start, seed 2", start, 2);
    random_walk("random walk, start, seed 3", start, 3);
    random_walk("random walk, kiwipete, seed 1", kiwipete, 1);
    random_walk("random walk, kiwipete, seed 2", kiwipete, 2);
}

// ----------------------------------------------------------------

int main(void)
{
    // No output buffer: when the final assert aborts, nothing printed is lost.
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("== make cases ==\n");
    test_make_cases();
    printf("\n== round trip (depth 2) ==\n");
    test_round_trip();
    printf("\n== random walk ==\n");
    test_random_walk();

    printf("\n%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
