#undef NDEBUG

#include <stdio.h>
#include <assert.h>

#include "engine/board.h"
#include "engine/fen.h"
#include "engine/attack.h"

/*
 * is_square_attacked, one piece type at a time, so a failure points
 * straight at the broken branch. `defender` is the side being attacked:
 * the attacker is always the other color.
 *
 * Expected values were checked against a reference engine (python-chess).
 */

typedef struct
{
    const char *name;
    const char *fen;
    const char *square;
    enum Color defender;
    bool expected;
} AttackCase;

static const AttackCase attack_cases[] = {
    // White pawn attacks diagonally up, never straight or backwards
    {"white pawn: diagonal up",    "k6K/8/8/8/3P4/8/8/8 w - - 0 1", "e5", Color_BLACK, true},
    {"white pawn: other diagonal", "k6K/8/8/8/3P4/8/8/8 w - - 0 1", "c5", Color_BLACK, true},
    {"white pawn: not straight",   "k6K/8/8/8/3P4/8/8/8 w - - 0 1", "d5", Color_BLACK, false},
    {"white pawn: not backwards",  "k6K/8/8/8/3P4/8/8/8 w - - 0 1", "e3", Color_BLACK, false},

    // Black pawn attacks diagonally down
    {"black pawn: diagonal down",  "k6K/8/8/3p4/8/8/8/8 b - - 0 1", "e4", Color_WHITE, true},
    {"black pawn: other diagonal", "k6K/8/8/3p4/8/8/8/8 b - - 0 1", "c4", Color_WHITE, true},
    {"black pawn: not straight",   "k6K/8/8/3p4/8/8/8/8 b - - 0 1", "d4", Color_WHITE, false},
    {"black pawn: not backwards",  "k6K/8/8/3p4/8/8/8/8 b - - 0 1", "e6", Color_WHITE, false},

    // Knight, including the h-file wrap
    {"knight: L jump",            "k6K/8/8/3N4/8/8/8/8 w - - 0 1", "e7", Color_BLACK, true},
    {"knight: not adjacent",      "k6K/8/8/3N4/8/8/8/8 w - - 0 1", "d6", Color_BLACK, false},
    {"knight h4: g6",             "k6K/8/8/8/7N/8/8/8 w - - 0 1",  "g6", Color_BLACK, true},
    {"knight h4: no wrap to a5",  "k6K/8/8/8/7N/8/8/8 w - - 0 1",  "a5", Color_BLACK, false},
    {"knight h4: no wrap to a3",  "k6K/8/8/8/7N/8/8/8 w - - 0 1",  "a3", Color_BLACK, false},

    // King
    {"king: adjacent",            "7k/8/8/8/4K3/8/8/8 w - - 0 1", "e5", Color_BLACK, true},
    {"king: diagonal",            "7k/8/8/8/4K3/8/8/8 w - - 0 1", "f3", Color_BLACK, true},
    {"king: two squares away",    "7k/8/8/8/4K3/8/8/8 w - - 0 1", "e6", Color_BLACK, false},

    // Sliders: stop at the first piece
    {"rook: along the rank",      "7K/8/8/8/R7/8/8/7k w - - 0 1",    "h4", Color_BLACK, true},
    {"rook: along the file",      "7K/8/8/8/R7/8/8/7k w - - 0 1",    "a8", Color_BLACK, true},
    {"rook: not diagonal",        "7K/8/8/8/R7/8/8/7k w - - 0 1",    "b5", Color_BLACK, false},
    {"rook: blocker is attacked", "7K/8/8/8/R2p4/8/8/7k w - - 0 1",  "d4", Color_BLACK, true},
    {"rook: behind a blocker",    "7K/8/8/8/R2p4/8/8/7k w - - 0 1",  "h4", Color_BLACK, false},
    {"bishop: long diagonal",     "K7/8/8/8/8/8/1B6/7k w - - 0 1",   "h8", Color_BLACK, true},
    {"bishop: not straight",      "K7/8/8/8/8/8/1B6/7k w - - 0 1",   "b5", Color_BLACK, false},
    {"queen: diagonal",           "8/8/7K/8/8/7k/8/q7 b - - 0 1",    "h8", Color_WHITE, true},
    {"queen: straight",           "8/8/7K/8/8/7k/8/q7 b - - 0 1",    "a8", Color_WHITE, true},
    {"queen: knight jump",        "8/8/7K/8/8/7k/8/q7 b - - 0 1",    "b3", Color_WHITE, false},

    // Color: own pieces never attack you
    {"own rook does not attack",  "7K/8/8/8/R7/8/8/7k w - - 0 1",    "h4", Color_WHITE, false},
    {"own pawn does not attack",  "k6K/8/8/8/3P4/8/8/8 w - - 0 1",   "e5", Color_WHITE, false},
};

static int failures = 0;

static void test_attacks(void)
{
    size_t case_count = sizeof(attack_cases) / sizeof(attack_cases[0]);

    for (size_t case_i = 0; case_i < case_count; case_i++)
    {
        const AttackCase *test = &attack_cases[case_i];
        Board board;
        assert(fen_parse(&board, test->fen) == FenError_OK);

        int8_t sq = (int8_t)square_from_name(test->square);
        bool got = is_square_attacked(&board, sq, test->defender);

        bool ok = got == test->expected;
        fprintf(stderr, "%-30s %s expected %-5s got %-5s %s\n",
                test->name, test->square,
                test->expected ? "true" : "false",
                got ? "true" : "false",
                ok ? "" : "<-- FAIL");
        if (!ok)
        {
            fprintf(stderr, "    fen: %s\n", test->fen);
            failures++;
        }
    }
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    test_attacks();
    fprintf(stderr, "\n%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
