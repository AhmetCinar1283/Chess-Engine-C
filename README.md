# Board Game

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


## Commands for build and tests

cd chess-engine
cmake -S . -B build -G Ninja     # first time only

cmake --build build
ctest --test-dir build --output-on-failure