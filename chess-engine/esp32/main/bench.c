#include <stdint.h>
#include <stdio.h>

#include "esp_timer.h"

#include "engine/game.h"
#include "engine/perft.h"

#include "bench.h"
#include "console.h"

void bench_run(void)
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
    console_read_line(wait, sizeof(wait));
}
