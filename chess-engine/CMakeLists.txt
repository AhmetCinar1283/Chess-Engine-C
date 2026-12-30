# Build recipe of the chess engine.
# When you add a new .c file, add it to the matching list below.

# Oldest CMake version that may read this file.
cmake_minimum_required(VERSION 3.20)

# Project name and language.
project(chess_engine C)

# Use C17, and fail if the compiler does not support it.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF) # plain C17, no GNU extensions

# Compiler warnings, for every target defined below.
add_compile_options(-Wall -Wextra -Wpedantic)

## SENITIZER MODE
# Turn on with -DSANITIZE=ON when configuring (meant for Clang).
option(SANITIZE "Build with AddressSanitizer and UBSan" OFF)

if(SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()


# ----- Engine: a library (no main) -----

# STATIC: its code is copied into each program that uses it.
add_library(engine STATIC
    src/engine/board.c
    src/engine/fen.c
    src/engine/move.c
    src/engine/movegen.c
    src/engine/attack.c
    src/engine/game.c
    src/engine/piece_moves.c
    src/engine/perft.c
    # new engine .c files go here
)

# Where #include "engine/board.h" is searched.
# PUBLIC: targets that link to engine get this folder too.
target_include_directories(engine PUBLIC src)


# ----- CLI: the terminal program -----

# add_executable(name files...) creates name.exe
add_executable(chess_cli
    src/cli/main.c
    src/cli/print.c
    # new CLI .c files go here
)

# chess_cli uses engine. The engine never links to the CLI.
target_link_libraries(chess_cli PRIVATE engine)


# ----- Tests: one small program per test file -----

# Turns on CTest.
enable_testing()

# For a new test, copy these three lines and change the names.
add_executable(test_square tests/test_square.c)
target_link_libraries(test_square PRIVATE engine)
add_test(NAME square COMMAND test_square) # passes if the exit code is 0

add_executable(test_fen tests/test_fen.c)
target_link_libraries(test_fen PRIVATE engine)
add_test(NAME fen COMMAND test_fen)

add_executable(test_board tests/test_board.c)
target_link_libraries(test_board PRIVATE engine)
add_test(NAME board COMMAND test_board)

add_executable(test_move tests/test_move.c)
target_link_libraries(test_move PRIVATE engine)
add_test(NAME move COMMAND test_move)

add_executable(test_movegen tests/test_movegen.c)
target_link_libraries(test_movegen PRIVATE engine)
add_test(NAME movegen COMMAND test_movegen)

add_executable(test_makemove tests/test_makemove.c)
target_link_libraries(test_makemove PRIVATE engine)
add_test(NAME makemove COMMAND test_makemove)

add_executable(test_attack tests/test_attack.c)
target_link_libraries(test_attack PRIVATE engine)
add_test(NAME attack COMMAND test_attack)

add_executable(test_legal tests/test_legal.c)
target_link_libraries(test_legal PRIVATE engine)
add_test(NAME legal COMMAND test_legal)

add_executable(test_game tests/test_game.c)
target_link_libraries(test_game PRIVATE engine)
add_test(NAME game COMMAND test_game)

add_executable(test_perft tests/test_perft.c)
target_link_libraries(test_perft PRIVATE engine)
add_test(NAME perft COMMAND test_perft)
