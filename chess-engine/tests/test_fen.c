#undef NDEBUG

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "engine/board.h"
#include "engine/fen.h"

/*
 * FEN tests, table driven: to test something new, add a row to a table.
 *
 * fen_parse checks two layers:
 *   1. format:  can the text be read at all?
 *   2. engine:  does the board keep the promises the engine relies on?
 *               (castling right -> king and rook on their start squares,
 *                en passant square -> empty, enemy pawn in front of it)
 * It does NOT check "is this a real chess position?" (piece counts,
 * missing kings, pawns on the last rank...). Those FENs must parse.
 *
 * Every case runs even if an earlier one fails, and each failure is
 * printed with its FEN, so one run shows all problems at once.
 */

static int failures = 0;

static const char *error_name(enum FenError error)
{
    switch (error)
    {
    case FenError_OK:
        return "OK";
    case FenError_NULL_ARG:
        return "NULL_ARG";
    case FenError_PLACEMENT:
        return "PLACEMENT";
    case FenError_SIDE:
        return "SIDE";
    case FenError_CASTLING:
        return "CASTLING";
    case FenError_EN_PASSANT:
        return "EN_PASSANT";
    case FenError_COUNTERS:
        return "COUNTERS";
    case FenError_FIELDS:
        return "FIELDS";
    case FenError_POSITIONAL:
        return "POSITIONAL";
    }
    return "?";
}

/* ------------------------------------------------------------------ */
/* 1. Round trip: parse must succeed, format must give the same text.  */
/* ------------------------------------------------------------------ */

typedef struct
{
    const char *name;
    const char *fen;
} GoodFen;

static const GoodFen good_fens[] = {
    // Real games
    {"start position", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"},
    {"after 1.e4", "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1"},
    {"after 1.e4 d5 2.e5 f5", "rnbqkbnr/ppp1p1pp/8/3pPp2/8/8/PPPP1PPP/RNBQKBNR w KQkq f6 0 3"},
    {"kiwipete", "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"},
    {"endgame, no rights", "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"},

    // Castling rights: any subset, as long as the pieces are there
    {"only K", "r3k2r/8/8/8/8/8/8/R3K2R w K - 0 1"},
    {"only Q", "r3k2r/8/8/8/8/8/8/R3K2R w Q - 0 1"},
    {"only k", "r3k2r/8/8/8/8/8/8/R3K2R b k - 0 1"},
    {"only q", "r3k2r/8/8/8/8/8/8/R3K2R b q - 0 1"},
    {"Kq", "r3k2r/8/8/8/8/8/8/R3K2R w Kq - 0 1"},
    {"K with no a1 rook", "4k3/8/8/8/8/8/8/4K2R w K - 0 1"},
    {"q with no h8 rook", "r3k3/8/8/8/8/8/8/4K3 b q - 0 1"},

    // En passant
    {"en passant for black", "k6K/8/8/8/3pP3/8/8/8 b - e3 0 1"},
    {"en passant on a-file", "7K/8/8/pP6/8/8/8/7k w - a6 0 1"},
    {"en passant on h-file", "K7/8/8/8/6pP/8/8/k7 b - h3 0 1"},

    // Not real chess, but the engine can work with them: must parse
    {"pawn on last rank", "k3P2K/8/8/8/8/8/8/p7 w - - 0 1"},
    {"four bishops", "4k3/8/8/8/8/8/8/BBBBK3 w - - 0 1"},

    // Counters
    {"counters at max", "k6K/8/8/8/8/8/8/8 w - - 65535 65535"},
    {"halfmove 100", "8/8/8/8/8/8/8/4K2k b - - 100 80"},

    // Side to move may be in check (or mated): only the other side may not
    {"side to move in check", "4k3/8/8/8/8/8/8/4r1K1 w - - 0 1"},
    {"checkmate position", "R5k1/5ppp/8/8/8/8/8/6K1 b - - 0 1"},
};

static void test_round_trip(void)
{
    size_t count = sizeof(good_fens) / sizeof(good_fens[0]);

    for (size_t i = 0; i < count; i++)
    {
        const GoodFen *test = &good_fens[i];
        Board board;
        board_reset(&board);
        char out[MIN_FEN_BUFFER] = {0};

        enum FenError parsed = fen_parse(&board, test->fen);
        if (parsed != FenError_OK)
        {
            fprintf(stderr, "round trip %-30s parse gave %s <-- FAIL\n    fen: %s\n",
                    test->name, error_name(parsed), test->fen);
            failures++;
            continue;
        }

        enum FenError formatted = fen_format(&board, out);
        if (formatted != FenError_OK || strcmp(out, test->fen) != 0)
        {
            fprintf(stderr, "round trip %-30s <-- FAIL\n    in:  %s\n    out: %s\n",
                    test->name, test->fen, out);
            failures++;
            continue;
        }

        fprintf(stderr, "round trip %-30s ok\n", test->name);
    }
}

/* ------------------------------------------------------------------ */
/* 2. Fields: parse must put the right values into the Board.          */
/* ------------------------------------------------------------------ */

typedef struct
{
    const char *square; // NULL = no check
    int piece;          // signed: + white, - black
} SquareCheck;

typedef struct
{
    const char *name;
    const char *fen;
    enum Color side;
    uint8_t castling;
    const char *en_passant; // NULL = NO_SQUARE
    uint16_t halfmove;
    uint16_t fullmove;
    SquareCheck squares[3]; // square NULL ends the list early
} FieldCase;

static const FieldCase field_cases[] = {
    {"start position",
     "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
     Color_WHITE, CASTLE_ALL, NULL, 0, 1,
     {{"a1", PieceType_ROOK}, {"e8", -PieceType_KING}, {"d2", PieceType_PAWN}}},
    {"black to move, en passant e3",
     "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1",
     Color_BLACK, CASTLE_ALL, "e3", 0, 1,
     {{"e4", PieceType_PAWN}, {"e2", PieceType_EMPTY}, {NULL, 0}}},
    {"each castling letter sets its own bit: K",
     "r3k2r/8/8/8/8/8/8/R3K2R w K - 0 1",
     Color_WHITE, CASTLE_W_OO, NULL, 0, 1,
     {{NULL, 0}}},
    {"each castling letter sets its own bit: Q",
     "r3k2r/8/8/8/8/8/8/R3K2R w Q - 0 1",
     Color_WHITE, CASTLE_W_OOO, NULL, 0, 1,
     {{NULL, 0}}},
    {"each castling letter sets its own bit: k",
     "r3k2r/8/8/8/8/8/8/R3K2R w k - 0 1",
     Color_WHITE, CASTLE_B_OO, NULL, 0, 1,
     {{NULL, 0}}},
    {"each castling letter sets its own bit: q",
     "r3k2r/8/8/8/8/8/8/R3K2R w q - 0 1",
     Color_WHITE, CASTLE_B_OOO, NULL, 0, 1,
     {{NULL, 0}}},
    {"no castling rights",
     "r3k2r/8/8/8/8/8/8/R3K2R w - - 0 1",
     Color_WHITE, 0, NULL, 0, 1,
     {{NULL, 0}}},
    {"en passant d6 for white",
     "k6K/8/8/3pP3/8/8/8/8 w - d6 0 1",
     Color_WHITE, 0, "d6", 0, 1,
     {{"d5", -PieceType_PAWN}, {"e5", PieceType_PAWN}, {"d6", PieceType_EMPTY}}},
    {"counters",
     "8/8/8/8/8/8/8/4K2k b - - 37 120",
     Color_BLACK, 0, NULL, 37, 120,
     {{"e1", PieceType_KING}, {"h1", -PieceType_KING}, {"a8", PieceType_EMPTY}}},
};

static void test_fields(void)
{
    size_t count = sizeof(field_cases) / sizeof(field_cases[0]);
    size_t square_len = sizeof(field_cases[0].squares) / sizeof(field_cases[0].squares[0]);

    for (size_t i = 0; i < count; i++)
    {
        const FieldCase *test = &field_cases[i];
        int failures_before = failures;
        Board board;
        board_reset(&board);

        enum FenError parsed = fen_parse(&board, test->fen);
        if (parsed != FenError_OK)
        {
            fprintf(stderr, "fields %-42s parse gave %s <-- FAIL\n    fen: %s\n",
                    test->name, error_name(parsed), test->fen);
            failures++;
            continue;
        }

        fprintf(stderr, "fields %-42s\n", test->name);

        if (board.side_to_move != test->side)
        {
            fprintf(stderr, "    side: expected %d, got %d\n", test->side, board.side_to_move);
            failures++;
        }
        if (board.castling_rights != test->castling)
        {
            fprintf(stderr, "    castling bits: expected %d, got %d\n", test->castling, board.castling_rights);
            failures++;
        }

        int expected_ep = test->en_passant == NULL ? NO_SQUARE : square_from_name(test->en_passant);
        if (board.en_passant_sq != expected_ep)
        {
            fprintf(stderr, "    en passant index: expected %d, got %d\n", expected_ep, board.en_passant_sq);
            failures++;
        }
        if (board.halfmove_clock != test->halfmove)
        {
            fprintf(stderr, "    halfmove: expected %d, got %d\n", test->halfmove, board.halfmove_clock);
            failures++;
        }
        if (board.fullmove_number != test->fullmove)
        {
            fprintf(stderr, "    fullmove: expected %d, got %d\n", test->fullmove, board.fullmove_number);
            failures++;
        }

        for (size_t k = 0; k < square_len && test->squares[k].square != NULL; k++)
        {
            int got = board.squares[square_from_name(test->squares[k].square)];
            if (got != test->squares[k].piece)
            {
                fprintf(stderr, "    square %s: expected %d, got %d\n",
                        test->squares[k].square, test->squares[k].piece, got);
                failures++;
            }
        }

        if (failures > failures_before)
            fprintf(stderr, "    <-- FAIL\n    fen: %s\n", test->fen);
    }
}

/* ------------------------------------------------------------------ */
/* 3. Bad FENs: the right error, and the board is left untouched.      */
/* ------------------------------------------------------------------ */

typedef struct
{
    const char *name;
    const char *fen;
    enum FenError expected;
} BadFen;

static const BadFen bad_fens[] = {
    // Field 1: placement
    {"7 ranks", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP w KQkq - 0 1", FenError_PLACEMENT},
    {"9 ranks", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR/8 w KQkq - 0 1", FenError_PLACEMENT},
    {"9 squares in a rank", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNRR w KQkq - 0 1", FenError_PLACEMENT},
    {"7 squares in a rank", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBN w KQkq - 0 1", FenError_PLACEMENT},
    {"digit 9", "rnbqkbnr/pppppppp/9/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", FenError_PLACEMENT},
    {"digit 0", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBN0 w KQkq - 0 1", FenError_PLACEMENT},
    {"unknown letter", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNx w KQkq - 0 1", FenError_PLACEMENT},
    {"digits overflow a rank", "8/8/8/8/8/8/8/44P w - - 0 1", FenError_PLACEMENT},
    {"empty string", "", FenError_PLACEMENT},

    // Field 2: side to move
    {"side W", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR W KQkq - 0 1", FenError_SIDE},
    {"side x", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1", FenError_SIDE},

    // Field 3: castling, format
    {"castling letter x", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQxq - 0 1", FenError_CASTLING},

    // Field 3: castling, the pieces must be on their start squares
    {"K, no rook on h1", "r3k2r/8/8/8/8/8/8/R3K3 w K - 0 1", FenError_CASTLING},
    {"Q, no rook on a1", "r3k2r/8/8/8/8/8/8/4K2R w Q - 0 1", FenError_CASTLING},
    {"k, no rook on h8", "r3k3/8/8/8/8/8/8/R3K2R w k - 0 1", FenError_CASTLING},
    {"q, no rook on a8", "4k2r/8/8/8/8/8/8/R3K2R w q - 0 1", FenError_CASTLING},
    {"K, white king on d1", "r3k2r/8/8/8/8/8/8/R2K3R w K - 0 1", FenError_CASTLING},
    {"q, black king on d8", "r2k3r/8/8/8/8/8/8/R3K2R w q - 0 1", FenError_CASTLING},
    {"KQ, king not on start square", "8/8/8/8/8/8/8/7K w KQ - 0 1", FenError_CASTLING},
    {"K, black rook on h1", "r3k2r/8/8/8/8/8/8/R3K2r w K - 0 1", FenError_CASTLING},
    {"k, white rook on h8", "r3k2R/8/8/8/8/8/8/R3K2R w k - 0 1", FenError_CASTLING},
    {"K, black king on e1", "r3k2r/8/8/8/8/8/8/R3k2R w K - 0 1", FenError_CASTLING},

    // Field 4: en passant, format
    {"en passant e9", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq e9 0 1", FenError_EN_PASSANT},
    {"en passant i6", "8/8/8/8/8/8/8/8 w - i6 0 1", FenError_EN_PASSANT},

    // Field 4: en passant, the board must agree
    {"en passant rank 3, white to move", "8/8/8/8/4p3/8/8/8 w - e3 0 1", FenError_EN_PASSANT},
    {"en passant rank 6, black to move", "8/8/8/3P4/8/8/8/8 b - d6 0 1", FenError_EN_PASSANT},
    {"en passant, no pawn in front", "8/8/8/8/8/8/8/8 w - d6 0 1", FenError_EN_PASSANT},
    {"en passant, own pawn in front", "8/8/8/3P4/8/8/8/8 w - d6 0 1", FenError_EN_PASSANT},
    {"en passant, black own pawn in front", "8/8/8/8/3p4/8/8/8 b - d3 0 1", FenError_EN_PASSANT},
    {"en passant, knight in front", "8/8/8/3n4/8/8/8/8 w - d6 0 1", FenError_EN_PASSANT},
    {"en passant square not empty", "8/8/3n4/3p4/8/8/8/8 w - d6 0 1", FenError_EN_PASSANT},

    // Fields 5-6: counters
    {"halfmove too large", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 99999 1", FenError_COUNTERS},
    {"halfmove 65536", "8/8/8/8/8/8/8/8 w - - 65536 1", FenError_COUNTERS},
    {"fullmove too large", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 70000", FenError_COUNTERS},
    {"fullmove 0", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 0", FenError_COUNTERS},
    {"halfmove not a number", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - x 1", FenError_COUNTERS},
    {"negative halfmove", "8/8/8/8/8/8/8/8 w - - -1 1", FenError_COUNTERS},

    // Missing fields, missing spaces, extra text
    {"only placement", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR", FenError_FIELDS},
    {"stops after side", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w", FenError_FIELDS},
    {"fullmove missing", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0", FenError_FIELDS},
    {"side wb", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR wb KQkq - 0 1", FenError_FIELDS},
    {"trailing space", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1 ", FenError_FIELDS},
    // Kings: exactly one per side, and the side NOT to move is not in check
    {"empty board", "8/8/8/8/8/8/8/8 w - - 0 1", FenError_POSITIONAL},
    {"no kings", "8/8/8/8/3N4/8/8/8 w - - 0 1", FenError_POSITIONAL},
    {"no white king", "4k3/8/8/8/8/8/8/8 w - - 0 1", FenError_POSITIONAL},
    {"no black king", "8/8/8/8/8/8/8/4K3 w - - 0 1", FenError_POSITIONAL},
    {"two white kings", "4k3/8/8/8/8/8/8/K3K3 w - - 0 1", FenError_POSITIONAL},
    {"two black kings", "k3k3/8/8/8/8/8/8/4K3 w - - 0 1", FenError_POSITIONAL},
    {"side not to move in check", "4k3/8/8/8/8/8/8/4R1K1 w - - 0 1", FenError_POSITIONAL},
    {"kings next to each other", "8/8/8/8/8/8/8/3kK3 w - - 0 1", FenError_POSITIONAL},
    {"trailing text", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1x", FenError_FIELDS},
};

static void test_bad_fens(void)
{
    size_t count = sizeof(bad_fens) / sizeof(bad_fens[0]);

    for (size_t i = 0; i < count; i++)
    {
        const BadFen *test = &bad_fens[i];
        Board board;
        board_reset(&board);
        Board before = board;

        enum FenError got = fen_parse(&board, test->fen);
        bool code_ok = got == test->expected;
        bool untouched = memcmp(&board, &before, sizeof(board)) == 0;

        fprintf(stderr, "bad fen %-38s expected %-10s got %-10s%s\n",
                test->name, error_name(test->expected), error_name(got),
                code_ok ? "" : " <-- FAIL");
        if (!code_ok)
            failures++;

        // On any error the caller's board must stay as it was.
        if (!untouched)
        {
            fprintf(stderr, "    board was changed <-- FAIL\n");
            failures++;
        }

        if (!code_ok || !untouched)
            fprintf(stderr, "    fen: %s\n", test->fen);
    }
}

/* ------------------------------------------------------------------ */
/* 4. NULL arguments                                                   */
/* ------------------------------------------------------------------ */

static void check_null(const char *name, enum FenError got)
{
    bool ok = got == FenError_NULL_ARG;
    fprintf(stderr, "null arg %-30s got %-10s%s\n", name, error_name(got), ok ? "" : " <-- FAIL");
    if (!ok)
        failures++;
}

static void test_null_args(void)
{
    Board board;
    board_reset(&board);
    char out[MIN_FEN_BUFFER];

    check_null("fen_parse(NULL, fen)", fen_parse(NULL, good_fens[0].fen));
    check_null("fen_parse(board, NULL)", fen_parse(&board, NULL));
    check_null("fen_format(NULL, out)", fen_format(NULL, out));
    check_null("fen_format(board, NULL)", fen_format(&board, NULL));
}

int main(void)
{
    test_round_trip();
    test_fields();
    test_bad_fens();
    test_null_args();

    fprintf(stderr, "\n%d failure(s)\n", failures);
    assert(failures == 0);
    return 0;
}
