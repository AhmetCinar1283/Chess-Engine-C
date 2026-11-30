#include <stdio.h>

#include "engine/board.h"
#include "engine/fen.h"
#include "cli/print.h"


typedef struct
{
    int brd_direction;
    char fen_str[80];                     // 8 * 8 + 7 max value
    char brd_str[64 + 64 + 56 + 10 + 20]; // Squares + spaces + labels, '\n' and '\0' + safety margin
} Board_Settings;




int main(void)
{
    Board board = {0};
    board.play_turn = 1;

    Board_Settings brd_settings = {0};
    brd_settings.brd_direction = 1;
    brd_settings.fen_str[0] = '\0';
    brd_settings.brd_str[0] = '\0';

    get_start_position(board.brd_int);
    print_board(board.brd_int, brd_settings.brd_str, brd_settings.brd_direction);
    printf("\n, direction -1:\n");
    print_board(board.brd_int, brd_settings.brd_str, -1);

    FEN_board(board.brd_int, brd_settings.fen_str);
    printf("\nFEN: %s\n", brd_settings.fen_str);
    return 0;
}
