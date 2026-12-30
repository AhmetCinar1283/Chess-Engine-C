#include <stdio.h>

#include "engine/board.h"
#include "engine/fen.h"
#include "cli/print.h"

void see_fen_parse(void);
void see_fen_format(void);

typedef struct
{
    int brd_direction;
    char fen_str[MIN_FEN_BUFFER];                     // 8 * 8 + 7 max value
    char brd_str[64 + 64 + 56 + 10 + 20]; // Squares + spaces + labels, '\n' and '\0' + safety margin
} Board_Settings;

int main(void)
{
    see_fen_format();
    return 0;
}

void see_fen_format(void)
{
    Board board = {0};

    char fen1[MIN_FEN_BUFFER] = "r1bqkbnr/pppp1ppp/2n5/1B2p3/4P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 0 1";
    char fen_str[MIN_FEN_BUFFER];

    fen_parse(&board, fen1);
    print_board(&board, Color_WHITE);
    fen_format(&board, fen_str);

    printf("fen_str: \"%s\"", fen_str);
}

void see_fen_parse(void)
{
    Board board = {0};

    board_reset(&board);
    board.side_to_move = Color_BLACK;
    board.castling_rights = 0;

    char fen1[MIN_FEN_BUFFER] = "r1bqkbnr/pppp1ppp/2n5/1B2p3/4P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 0 1";
    enum FenError parse_result = fen_parse(&board, fen1);

    if (parse_result == FenError_OK)
    {
        print_board(&board, Color_WHITE);
        printf("side:       %d\n", board.side_to_move);
        printf("castling:   %d%d%d%d%d%d%d%d\n", (board.castling_rights >> 7) & 1, (board.castling_rights >> 6) & 1, (board.castling_rights >> 5) & 1, (board.castling_rights >> 4) & 1, (board.castling_rights >> 3) & 1, (board.castling_rights >> 2) & 1, (board.castling_rights >> 1) & 1, board.castling_rights & 1);
        printf("en_passant: %d\n", board.en_passant_sq);
        printf("half_move:  %d\n", board.halfmove_clock);
        printf("full_move:  %d\n", board.fullmove_number);
    }
    else
    {
        printf("Error: %d", parse_result);
    }
}