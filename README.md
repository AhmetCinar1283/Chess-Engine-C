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


## Build and test

Needs [CMake](https://cmake.org/) (3.20+), [Ninja](https://ninja-build.org/) and GCC on your `PATH`.
The sanitizer build also needs Clang from MSYS2 CLANG64 (`pacman -S mingw-w64-clang-x86_64-clang`).
Run every command in the `chess-engine` folder.

### First time only (configure)

```sh
# normal build (GCC)
cmake -S . -B build -G Ninja

# sanitizer build (Clang + AddressSanitizer/UBSan, with line numbers)
cmake -S . -B build-sanitizer -G Ninja -DCMAKE_C_COMPILER=C:/msys64/clang64/bin/clang.exe -DSANITIZE=ON -DCMAKE_BUILD_TYPE=Debug
```

### Every time (build and test)

```sh
cmake --build build
ctest --test-dir build --output-on-failure

cmake --build build-sanitizer
ctest --test-dir build-sanitizer --output-on-failure
```

Sanitizer tests need `C:\msys64\clang64\bin` on `PATH` at run time. The VS Code terminal of this
workspace adds it (`.vscode/settings.json`); in other terminals they fail with `0xc0000135` (DLL not found).

### Run the demo

`.\build\chess_cli.exe` on Windows PowerShell, `./build/chess_cli` on macOS and Linux.