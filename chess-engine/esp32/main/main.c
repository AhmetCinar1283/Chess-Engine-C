#include "chess_tui.h"
#include "console.h"

void app_main(void)
{
    console_init();
    chess_tui_run();
}
