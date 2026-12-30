// Terminal over the serial port: keyboard input and screen codes.
// Knows nothing about chess, so other games can use it.
#ifndef CONSOLE_INCLUDED
#define CONSOLE_INCLUDED

#include <stddef.h>

// ANSI escape codes: instructions to the terminal, not visible text.
#define CLEAR_SCREEN "\033[2J\033[H"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_RED "\033[0;31m"
#define COLOR_RESET "\033[0m"

// Call once before reading.
void console_init(void);

// Like Python's input(): reads one line into buf, at most size - 1 characters.
void console_read_line(char *buf, size_t size);

#endif
