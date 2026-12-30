# The application component: app_main and the serial game loop.
idf_component_register(
    SRCS
        "chess_serial.c"
    INCLUDE_DIRS
        "."
    # Components this one uses. Writing the list turns off main's default
    # of depending on every component. freertos, esp_system, log, ... are
    # "common requirements": every component gets them without listing.
    PRIV_REQUIRES
        engine
)
