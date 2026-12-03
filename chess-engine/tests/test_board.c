#undef NDEBUG

#include <assert.h>

#include "engine/board.h"

static void test_start_position(void);
static void test_piece_helpers(void);
static void test_square_helpers(void);

int main(void)
{
    Board board = {0};
    enum { piece_count = 5 };

    board_reset(&board);

    int piece_nums[piece_count] = { 
        PieceType_ROOK * Color_WHITE,
        PieceType_KING * Color_WHITE,
        PieceType_KING * Color_BLACK,
        PieceType_QUEEN * Color_BLACK,
        PieceType_EMPTY
    };
    char sq_names[piece_count][3] = {
        "a1", "e1", "e8", "d8", "e4",
    };

    assert(board.side_to_move == Color_WHITE);

    for (int i = 0; i < piece_count; i++)
    {
        int sq_i = square_from_name(sq_names[i]);
        
        assert(piece_nums[i] == board.squares[sq_i]);
    }

    test_start_position();
    test_piece_helpers();
    test_square_helpers();

    return 0;
}

// Whole start position: piece counts per side, pawns on ranks 2 and 7, middle empty.
static void test_start_position(void)
{
    Board board;
    board_reset(&board);

    int white = 0;
    int black = 0;
    for (int sq = 0; sq < SQUARE_COUNT; sq++)
    {
        enum Color c = piece_color(board.squares[sq]);
        if (c == Color_WHITE)
        {
            white++;
        }
        else if (c == Color_BLACK)
        {
            black++;
        }
    }
    assert(white == 16);
    assert(black == 16);

    for (int file = 0; file < BOARD_W; file++)
    {
        assert(board.squares[square_index(file, 1)] == PieceType_PAWN * Color_WHITE);
        assert(board.squares[square_index(file, 6)] == PieceType_PAWN * Color_BLACK);

        // Each back rank piece is mirrored: same type, opposite color.
        assert(board.squares[square_index(file, 0)] == -board.squares[square_index(file, 7)]);

        for (int rank = 2; rank <= 5; rank++)
        {
            assert(board.squares[square_index(file, rank)] == PieceType_EMPTY);
        }
    }

    // board_reset must overwrite everything, even a dirty board.
    for (int sq = 0; sq < SQUARE_COUNT; sq++)
    {
        board.squares[sq] = PieceType_QUEEN;
    }
    board.side_to_move = Color_BLACK;
    board_reset(&board);
    assert(board.squares[square_from_name("e4")] == PieceType_EMPTY);
    
    assert(board.side_to_move == Color_WHITE);
    assert(board.castling_rights == CASTLE_ALL);
    assert(board.en_passant_sq == NO_SQUARE);
    assert(board.fullmove_number == 1);
    assert(board.halfmove_clock == 0);
}

static void test_piece_helpers(void)
{
    assert(piece_color(PieceType_KNIGHT * Color_WHITE) == Color_WHITE);
    assert(piece_color(PieceType_KNIGHT * Color_BLACK) == Color_BLACK);
    assert(piece_color(PieceType_EMPTY) == Color_NONE);

    assert(piece_type(PieceType_KNIGHT * Color_WHITE) == PieceType_KNIGHT);
    assert(piece_type(PieceType_KNIGHT * Color_BLACK) == PieceType_KNIGHT);
    assert(piece_type(PieceType_KING * Color_BLACK) == PieceType_KING);
    assert(piece_type(PieceType_EMPTY) == PieceType_EMPTY);
}

static void test_square_helpers(void)
{
    // e4 = file 4, rank 3, index 28
    assert(square_file(28) == 4);
    assert(square_rank(28) == 3);
    assert(square_index(4, 3) == 28);

    // corners
    assert(square_index(0, 0) == 0);  // a1
    assert(square_index(7, 0) == 7);  // h1
    assert(square_index(0, 7) == 56); // a8
    assert(square_index(7, 7) == 63); // h8

    // Splitting and joining back gives the same square.
    for (int sq = 0; sq < SQUARE_COUNT; sq++)
    {
        assert(square_index(square_file(sq), square_rank(sq)) == sq);
    }
}