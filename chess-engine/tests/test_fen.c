#undef NDEBUG

#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "engine/board.h"
#include "engine/fen.h"

static void spanish_opening(Board *board);
static void empty_board(Board *board);

int main(void)
{
    Board board;

    board_reset(&board);

    char fen_of_start_position[72] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR";
    char fen_of_spanish_opening[72] = "r1bqkbnr/pppp1ppp/2n5/1B2p3/4P3/5N2/PPPP1PPP/RNBQK2R";
    char fen_of_empty_board[20] = "8/8/8/8/8/8/8/8";
    char test_fen[72] = {0};

    fen_write_placement(&board, test_fen);
    assert(strcmp(test_fen, fen_of_start_position) == 0);

    memset(test_fen, 0, sizeof(test_fen));
    spanish_opening(&board);
    fen_write_placement(&board, test_fen);
    assert(strcmp(test_fen, fen_of_spanish_opening) == 0);

    memset(test_fen, 0, sizeof(test_fen));
    empty_board(&board);
    fen_write_placement(&board, test_fen);
    assert(strcmp(test_fen, fen_of_empty_board) == 0);

    return 0;
}

static void empty_board(Board *board)
{
    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        board->squares[i] = PieceType_EMPTY;
    }
}

static void spanish_opening(Board *board)
{
    board_reset(board);

    board->squares[5] = PieceType_EMPTY;
    board->squares[6] = PieceType_EMPTY;
    board->squares[12] = PieceType_EMPTY;
    board->squares[52] = PieceType_EMPTY;
    board->squares[57] = PieceType_EMPTY;

    board->squares[21] = PieceType_KNIGHT * Color_WHITE;
    board->squares[28] = PieceType_PAWN * Color_WHITE;
    board->squares[33] = PieceType_BISHOP * Color_WHITE;
    board->squares[36] = PieceType_PAWN * Color_BLACK;
    board->squares[42] = PieceType_KNIGHT * Color_BLACK;

    board->side_to_move = Color_BLACK;
}