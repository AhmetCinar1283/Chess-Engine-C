# The application component: app_main, terminal console, chess TUI, speed test.
idf_component_register(
    SRCS
        "main.c"
        "console.c"
        "chess_tui.c"
        "bench.c"
        "../../src/cli/print.c"
    INCLUDE_DIRS
        "."
    # Components this one uses. Writing the list turns off main's default
    # of depending on every component. freertos, esp_system, log, ... are
    # "common requirements": every component gets them without listing.
    PRIV_REQUIRES
        engine
        esp_driver_uart
        esp_timer
)
