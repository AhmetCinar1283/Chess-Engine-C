#undef NDEBUG

#include <assert.h>
#include <string.h>

#include "engine/board.h"
#include "engine/fen.h"

static void test_round_trip(void);
static void test_bad_fens(void);
static void test_null_args(void);

// Valid FENs: parse, then format, must give back the same text.
static const char *good_fens[] = {
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
    "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1",
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
    "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
};

// Broken FENs and the error each one must return.
typedef struct
{
    const char *fen;
    enum FenError expected;
} BadFen;

static const BadFen bad_fens[] = {
    // Field 1: placement
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP w KQkq - 0 1", FenError_PLACEMENT},            // 7 ranks
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR/8 w KQkq - 0 1", FenError_PLACEMENT}, // 9 ranks
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNRR w KQkq - 0 1", FenError_PLACEMENT},  // 9 squares in a rank
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBN w KQkq - 0 1", FenError_PLACEMENT},    // 7 squares in a rank
    {"rnbqkbnr/pppppppp/9/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", FenError_PLACEMENT},   // digit 9
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBN0 w KQkq - 0 1", FenError_PLACEMENT},   // digit 0
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNx w KQkq - 0 1", FenError_PLACEMENT},   // unknown letter
    {"", FenError_PLACEMENT},                                                          // empty string

    // Field 2: side to move
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR W KQkq - 0 1", FenError_SIDE},

    // Field 3: castling rights
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQxq - 0 1", FenError_CASTLING},

    // Field 4: en passant
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq e9 0 1", FenError_EN_PASSANT},

    // Fields 5-6: counters
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 99999 1", FenError_COUNTERS}, // too large
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 70000", FenError_COUNTERS}, // too large
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 0", FenError_COUNTERS},     // fullmove starts at 1
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - x 1", FenError_COUNTERS},     // not a number

    // Missing fields, missing spaces, extra text
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR", FenError_FIELDS},
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w", FenError_FIELDS},
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0", FenError_FIELDS},
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR wb KQkq - 0 1", FenError_FIELDS},
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1 ", FenError_FIELDS},  // trailing space
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1x", FenError_FIELDS},  // trailing text
};

int main(void)
{
    test_round_trip();
    test_bad_fens();
    test_null_args();
    return 0;
}

static void test_round_trip(void)
{
    char out[128];
    size_t count = sizeof(good_fens) / sizeof(good_fens[0]);

    for (size_t i = 0; i < count; i++)
    {
        Board board = {0};
        assert(fen_parse(&board, good_fens[i]) == FenError_OK);
        assert(fen_format(&board, out) == FenError_OK);
        assert(strcmp(good_fens[i], out) == 0);
    }
}

static void test_bad_fens(void)
{
    size_t count = sizeof(bad_fens) / sizeof(bad_fens[0]);

    for (size_t i = 0; i < count; i++)
    {
        Board board;
        board_reset(&board);
        Board before = board;

        // The right error code, and the board is left untouched.
        assert(fen_parse(&board, bad_fens[i].fen) == bad_fens[i].expected);
        assert(memcmp(&board, &before, sizeof(board)) == 0);
    }
}

static void test_null_args(void)
{
    Board board;
    board_reset(&board);
    char out[128];

    assert(fen_parse(NULL, good_fens[0]) == FenError_NULL_ARG);
    assert(fen_parse(&board, NULL) == FenError_NULL_ARG);
    assert(fen_format(NULL, out) == FenError_NULL_ARG);
    assert(fen_format(&board, NULL) == FenError_NULL_ARG);
}
