#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "driver/uart.h"
#include "driver/uart_vfs.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"

#include "engine/game.h"
#include "engine/perft.h"
#include "cli/print.h"

// ANSI escape codes: instructions to the terminal, not visible text.
#define CLEAR_SCREEN "\033[2J\033[H"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_RED "\033[0;31m"
#define COLOR_RESET "\033[0m"

static const char *TAG = "GAME";

// Install the UART driver so that getchar() waits for a key.
static void console_init(void)
{
    uart_driver_install(CONFIG_ESP_CONSOLE_UART_NUM, 256, 0, 0, NULL, 0);
    uart_vfs_dev_use_driver(CONFIG_ESP_CONSOLE_UART_NUM);
    setvbuf(stdin, NULL, _IONBF, 0);
}

// Like Python's input(): read one line into buf, at most size - 1 characters.
static void read_line(char *buf, size_t size)
{
    size_t len = 0;

    while (true)
    {
        int c = getchar();

        if (c == '\n') // Enter
            break;

        if (c == '\b' || c == 127) // Backspace
        {
            if (len > 0)
            {
                len--;
                printf("\b \b"); // step back, overwrite with a space, step back
            }
        }
        else if (c >= ' ' && c < 127 && len < size - 1) // printable and it fits
        {
            buf[len] = c;
            len++;
            putchar(c); // the board does not echo by itself
        }
        fflush(stdout); // show it now, do not wait for a newline
    }

    buf[len] = '\0';
    putchar('\n');
}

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

static void speed_test(void)
{
    Game bench;
    for (int depth = 1; depth < 5; depth++)
    {
        game_reset(&bench);
        int64_t start = esp_timer_get_time();
        uint64_t nodes = perft(&bench.board, depth);
        int64_t us = esp_timer_get_time() - start;
        printf("depth %d: %llu nodes, %lld ms\n", depth, (unsigned long long)nodes, (long long)(us / 1000));
    }
    printf("Press Enter...");
    fflush(stdout);
    char wait[2];
    read_line(wait, sizeof(wait));
}

static void play_loop_tui(void)
{
    console_init();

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

        read_line(line, sizeof(line));

        if (strcmp(line, "new") == 0)
        {
            game_check(game_reset(&game), "reset", true);
            message = "New game";
            color = COLOR_GREEN;
        }
        else if (strcmp(line, "perft") == 0)
        {
            speed_test();
        }
        else if (!over)
        {
            enum GameError err = game_make_move(&game, line);

            message = err == GameError_OK ? "Move played" : "Illegal move";
            color = err == GameError_OK ? COLOR_GREEN : COLOR_RED;
        }
    }
}



void app_main(void)
{
    play_loop_tui();
}
