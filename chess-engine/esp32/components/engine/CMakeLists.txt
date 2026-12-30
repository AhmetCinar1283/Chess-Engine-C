# Wraps the chess engine (chess-engine/src/engine) as an ESP-IDF component.
# The sources are not copied: the paths point at the same files the PC build uses.
# Paths are relative to this folder:
#   ..        -> esp32/components
#   ../..     -> esp32
#   ../../..  -> chess-engine
# When you add an engine .c file, add it here too (and in chess-engine/CMakeLists.txt).

idf_component_register(
    SRCS
        "../../../src/engine/board.c"
        "../../../src/engine/fen.c"
        "../../../src/engine/move.c"
        "../../../src/engine/movegen.c"
        "../../../src/engine/attack.c"
        "../../../src/engine/game.c"
        "../../../src/engine/piece_moves.c"
        "../../../src/engine/perft.c"
    # Same as the PC build: #include "engine/board.h" is searched from src/.
    # INCLUDE_DIRS is public: components that require engine get it too.
    INCLUDE_DIRS
        "../../../src"
)

# ESP-IDF builds C as gnu23. The engine is written and tested as C17,
# so build it the same way here (the last -std flag wins).
target_compile_options(${COMPONENT_LIB} PRIVATE -std=c17)
