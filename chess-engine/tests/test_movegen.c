#undef NDEBUG

#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "engine/board.h"
#include "engine/fen.h"
#include "engine/movegen.h"

/*
 * Pseudo-legal moves for all pieces except castling, en passant
 * and promotion (lesson 5). Pieces of the side NOT to move are
 * never generated, so they only act as blockers or targets.
 */

// Count check: the number of moves, moves that must be there, moves that must not.
typedef struct
{
    const char *name;
    const char *fen;
    int expected_count;
    const char *must_have[4];     // NULL ends the list early
    const char *must_not_have[3]; // NULL ends the list early
} CountCase;

static const CountCase count_cases[] = {
    // Start position: 16 pawn moves + 4 knight moves
    {"start white",
     "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     20,
     {"e2e4", "a2a3", "g1f3", "b1a3"},
     {NULL}},
    {"start black",
     "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1",
     20,
     {"e7e5", "h7h6", "g8f6", "b8c6"},
     {NULL}},

    // Knight
    {"knight center",
     "8/8/8/8/3N4/8/8/8 w - - 0 1",
     8,
     {"d4e6", "d4b5", "d4c2", "d4f3"},
     {NULL}},
    {"knight h-file (wrap)",
     "8/8/8/8/7N/8/8/8 w - - 0 1",
     4,
     {"h4g6", "h4f5", "h4f3", "h4g2"},
     {"h4b5", "h4a6", "h4a2"}},
    {"knight corner",
     "8/8/8/8/8/8/8/N7 w - - 0 1",
     2,
     {"a1b3", "a1c2", NULL},
     {"a1h3", "a1g2"}},
    {"knight captures",
     "8/8/8/8/3N4/8/4r3/8 w - - 0 1",
     8,
     {"d4e2", NULL},
     {NULL}},

    // King
    {"king h-file (wrap)",
     "8/8/8/8/8/8/8/7K w - - 0 1",
     3,
     {"h1g1", "h1g2", "h1h2", NULL},
     {"h1a2", "h1a1"}},
    {"black king corner",
     "k7/8/8/8/8/8/8/8 b - - 0 1",
     3,
     {"a8b8", "a8a7", "a8b7", NULL},
     {"a8h7", "a8h8"}},
    {"king blocked by own pieces",
     "8/8/8/8/8/8/PPP5/KN6 w - - 0 1",
     9,
     {"b1d2", "c2c4", NULL},
     {"a1a2", "a1b1", "a1b2"}},
    {"king captures",
     "8/8/8/8/8/8/3p4/4K3 w - - 0 1",
     5,
     {"e1d2", "e1e2", NULL},
     {NULL}},

    // Pawn
    {"pawn push and capture",
     "8/8/8/3p4/4P3/8/8/8 w - - 0 1",
     2,
     {"e4e5", "e4d5", NULL},
     {"e4f5"}},
    {"black pawn push and capture",
     "8/8/8/3p4/4P3/8/8/8 b - - 0 1",
     2,
     {"d5d4", "d5e4", NULL},
     {"d5c4"}},
    {"pawn blocked, no forward capture",
     "8/8/8/8/8/4n3/4P3/8 w - - 0 1",
     0,
     {NULL},
     {"e2e3", "e2e4"}},
    {"double push target blocked",
     "8/8/8/8/4n3/8/4P3/8 w - - 0 1",
     1,
     {"e2e3", NULL},
     {"e2e4"}},
    {"pawn a-file (wrap)",
     "8/8/8/8/8/8/P6p/8 w - - 0 1",
     2,
     {"a2a3", "a2a4", NULL},
     {"a2h2"}},
    {"pawn h-file (wrap)",
     "8/8/8/p7/8/8/7P/8 w - - 0 1",
     2,
     {"h2h3", "h2h4", NULL},
     {"h2a4"}},
    {"black pawn h-file (wrap)",
     "8/P6p/8/8/8/8/8/8 b - - 0 1",
     2,
     {"h7h6", "h7h5", NULL},
     {"h7a7"}},
    {"pawn not on start rank",
     "8/8/8/8/8/4P3/8/8 w - - 0 1",
     1,
     {"e3e4", NULL},
     {"e3e5"}},

    // Pawn next to the board edge: captures must not read outside squares[]
    // Promotion comes in lesson 5; these counts will change then.
    {"pawn h7, capture off the board",
     "8/7P/8/8/8/8/8/8 w - - 0 1",
     1,
     {"h7h8", NULL},
     {"h7a8"}},
    {"black pawn a2, capture off the board",
     "8/8/8/8/8/8/p7/8 b - - 0 1",
     1,
     {"a2a1", NULL},
     {"a2h1"}},
    {"pawn on last rank",
     "4P3/8/8/8/8/8/8/8 w - - 0 1",
     0,
     {NULL},
     {NULL}},

    // Sliders: bishop, rook, queen
    {"rook corner",
     "8/8/8/8/8/8/8/R7 w - - 0 1",
     14,
     {"a1a2", "a1b1", "a1a8", "a1h1"},
     {"a1b2", NULL}},
    {"bishop center",
     "8/8/8/8/3B4/8/8/8 w - - 0 1",
     13,
     {"d4e5", "d4h8", "d4a1", "d4c3"},
     {"d4d5", "d4e4", NULL}},
    {"queen center",
     "8/8/8/8/3Q4/8/8/8 w - - 0 1",
     27,
     {"d4d5", "d4e5", "d4h8", "d4a4"},
     {"d4e6", "d4c2", NULL}},
    {"rook h-file (wrap)",
     "8/8/8/8/7R/8/8/8 w - - 0 1",
     14,
     {"h4g4", "h4a4", "h4h8", "h4h1"},
     {"h4a5", "h4a3", NULL}},
    {"bishop h-file (wrap)",
     "8/8/8/8/7B/8/8/8 w - - 0 1",
     7,
     {"h4g5", "h4d8", "h4g3", "h4e1"},
     {"h4a6", "h4a4", NULL}},
    {"rook stops at capture",
     "8/8/8/3p4/8/8/8/3R4 w - - 0 1",
     11,
     {"d1d2", "d1d5", "d1a1", "d1h1"},
     {"d1d6", "d1d7", "d1d8"}},
    {"rook blocked by own piece and capture",
     "8/8/8/8/8/P7/8/R1p5 w - - 0 1",
     4,
     {"a1a2", "a1b1", "a1c1", "a3a4"},
     {"a1a3", "a1a4", "a1d1"}},
    {"black queen corner, captures king",
     "8/8/8/8/8/8/8/q6K b - - 0 1",
     21,
     {"a1b1", "a1h1", "a1a8", "a1h8"},
     {NULL}},
    {"sliders only, all blocked",
     "8/8/8/8/8/8/PPPPPPPP/R1BQKB1R w - - 0 1",
     18,
     {"a1b1", "h1g1", NULL},
     {"e1f1", "c1d2", "d1e2"}},
};

// Flag check: find the move, then check its flag.
typedef struct
{
    const char *fen;
    const char *uci;
    enum MoveFlags flag;
} FlagCase;

static const FlagCase flag_cases[] = {
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", "e2e4", MoveFlag_DOUBLE_PUSH},
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", "e2e3", MoveFlag_MOVE},
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", "g1f3", MoveFlag_MOVE},
    {"8/8/8/3p4/4P3/8/8/8 w - - 0 1", "e4d5", MoveFlag_CAPTURE},
    {"8/8/8/3p4/4P3/8/8/8 b - - 0 1", "d5e4", MoveFlag_CAPTURE},
    {"8/8/8/8/3N4/8/4r3/8 w - - 0 1", "d4e2", MoveFlag_CAPTURE},
    {"8/8/8/8/3n4/8/4R3/8 b - - 0 1", "d4e2", MoveFlag_CAPTURE},
    {"8/8/8/8/8/8/3p4/4K3 w - - 0 1", "e1d2", MoveFlag_CAPTURE},
    {"8/8/8/3p4/8/8/8/3R4 w - - 0 1", "d1d4", MoveFlag_MOVE},
    {"8/8/8/3p4/8/8/8/3R4 w - - 0 1", "d1d5", MoveFlag_CAPTURE},
    {"8/8/8/8/8/8/8/q6K b - - 0 1", "a1h1", MoveFlag_CAPTURE},
    {"8/8/8/8/3B4/8/5r2/8 w - - 0 1", "d4f2", MoveFlag_CAPTURE},
};

// Python's `uci in list`: returns the move with that UCI text, or NULL.
static const Move *find_move(const MoveList *list, const char *uci)
{
    for (int i = 0; i < list->count; i++)
    {
        char text[6];
        if (move_to_uci(list->moves[i], text) != NULL && strcmp(text, uci) == 0)
            return &list->moves[i];
    }
    return NULL;
}

static void generate(const char *fen, MoveList *list)
{
    Board board;
    assert(fen_parse(&board, fen) == FenError_OK);
    movelist_pseudo(&board, list);
}

static void test_counts(void)
{
    size_t case_count = sizeof(count_cases) / sizeof(count_cases[0]);
    size_t have_len = sizeof(count_cases[0].must_have) / sizeof(count_cases[0].must_have[0]);
    size_t not_len = sizeof(count_cases[0].must_not_have) / sizeof(count_cases[0].must_not_have[0]);

    for (size_t case_i = 0; case_i < case_count; case_i++)
    {
        const CountCase *test = &count_cases[case_i];
        MoveList list = {0};
        generate(test->fen, &list);

        // stderr is not buffered, so this line shows even if an assert stops the program.
        fprintf(stderr, "%-34s expected %2d, got %2d\n", test->name, test->expected_count, list.count);
        assert(list.count == test->expected_count);

        // NULL ends the list: stop there.
        for (size_t k = 0; k < have_len && test->must_have[k] != NULL; k++)
            assert(find_move(&list, test->must_have[k]) != NULL);

        for (size_t k = 0; k < not_len && test->must_not_have[k] != NULL; k++)
            assert(find_move(&list, test->must_not_have[k]) == NULL);
    }
}

static void test_flags(void)
{
    size_t case_count = sizeof(flag_cases) / sizeof(flag_cases[0]);

    for (size_t case_i = 0; case_i < case_count; case_i++)
    {
        const FlagCase *test = &flag_cases[case_i];
        MoveList list = {0};
        generate(test->fen, &list);

        const Move *move = find_move(&list, test->uci);
        fprintf(stderr, "flag %-6s %s\n", test->uci, move != NULL ? "found" : "MISSING");
        assert(move != NULL);
        assert(move->flag == test->flag);
    }
}

int main(void)
{
    test_counts();
    test_flags();
    return 0;
}
