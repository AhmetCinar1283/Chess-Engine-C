#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "cli/print.h"
#include "engine/game.h"

#include "bench.h"
#include "chess_tui.h"
#include "console.h"

static const char *TAG = "GAME";

// Logs an engine error. fatal = stop this task for good.
static void game_check(enum GameError err, const char *what, bool fatal)
{
    if (err != GameError_OK)
    {
        ESP_LOGE(TAG, "%s: %s", what ? what : "(null)", game_error_str(err));
        if (fatal)
            vTaskSuspend(NULL);
    }
}

static void print_result(const Game *game)
{
    enum GameStatus status = game_get_status(game);

    if (status == GameStatus_CHECKMATE)
    {
        // The side to move is the one that got mated.
        const char *winner = game->board.side_to_move == Color_WHITE ? "Black" : "White";
        printf("Checkmate! %s wins.\n", winner);
    }
    else if (status == GameStatus_STALEMATE)
    {
        printf("Stalemate, draw.\n");
    }
    else
    {
        printf("Draw.\n");
    }
}

void chess_tui_run(void)
{
    Game game;
    char line[MOVE_UCI_SIZE];

    // What to say under the board after the next redraw.
    const char *message = "New game";
    const char *color = COLOR_GREEN;

    game_check(game_reset(&game), "reset", true);

    while (true)
    {
        printf(CLEAR_SCREEN);
        print_board(&game.board, Color_WHITE);
        printf("%s%s%s\n", color, message, COLOR_RESET);

        bool over = game_get_status(&game) != GameStatus_ONGOING;
        if (over)
        {
            print_result(&game);
            printf("Type 'new' to play again: ");
        }
        else
        {
            printf("%s to move: ", game.board.side_to_move == Color_WHITE ? "White" : "Black");
        }
        fflush(stdout);

        console_read_line(line, sizeof(line));

        if (strcmp(line, "new") == 0)
        {
            game_check(game_reset(&game), "reset", true);
            message = "New game";
            color = COLOR_GREEN;
        }
        else if (strcmp(line, "perft") == 0)
        {
            bench_run();
        }
        else if (!over)
        {
            enum GameError err = game_make_move(&game, line);

            message = err == GameError_OK ? "Move played" : "Illegal move";
            color = err == GameError_OK ? COLOR_GREEN : COLOR_RED;
        }
    }
}
