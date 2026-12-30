#include <stdio.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "engine/game.h"
#include "engine/fen.h"

// static values
static char movelist[MAX_MOVE_COUNT][MOVE_UCI_SIZE];

static const char *TAG = "GAME";
static void game_check(enum GameError err, const char *what, bool fatal)
{
    if (err != GameError_OK)
    {
        ESP_LOGE(TAG, "%s: %s", what ? what : "(null)", game_error_str(err));
        if (fatal)
            vTaskSuspend(NULL);
    }
}

void app_main(void)
{
    printf("Hello from ESP32-S3\n");

    Game game;
    char fen_str[MIN_FEN_BUFFER];
    int move_count = 0;
    enum GameError game_err;

    game_err = game_reset(&game);
    game_check(game_err, "reset", true);

    game_err = game_get_fen(&game, fen_str, sizeof(fen_str));
    game_check(game_err, "get_fen", true);
    printf("FEN: %s\n", fen_str);

    game_err = game_get_moves(&game, movelist, sizeof(movelist) / sizeof(movelist[0]), &move_count);
    game_check(game_err, "get_moves", true);
    if (move_count > 0)
    {
        game_err = game_make_move(&game, movelist[0]);
        game_check(game_err, "make_move", false);
    }

    game_err = game_get_fen(&game, fen_str, sizeof(fen_str));
    game_check(game_err, "get_fen", true);

    printf("FEN: %s\n", fen_str);
    printf("stack never used: %u bytes\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
}
