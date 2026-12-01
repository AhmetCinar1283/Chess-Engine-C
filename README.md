# Chess Engine

A C17 chess engine in development. The command-line demo prints the starting board and its FEN piece placement.

## Original Board Game notes

This project will have 3 major part:
- Board modules (C)         not started
- Frontend (mobile, web)    not started
- Backend and AI/ML         not started


## Purpose

User can play game or get analyse deeply easy and fast
Maybe in the future, play another players


## Techinacl purposes

Learning C and dart
Moduler architecture and connecting between modules
Learning my interest for myself
Optimization


Today: (will update every commit)
    There is no module yet. Doing nothing except preparing environment


## Build and run

Install [CMake](https://cmake.org/) (3.20+), [Ninja](https://ninja-build.org/), and a C17 compiler such as GCC or Clang. Make sure all three are on your `PATH`. After cloning the repo, open a terminal in the `chess-engine` folder and run:

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the demo with `.\build\chess_cli.exe` on Windows PowerShell or `./build/chess_cli` on macOS and Linux.
