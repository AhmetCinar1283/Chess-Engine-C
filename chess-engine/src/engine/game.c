#include <string.h>

#include "engine/game.h"
#include "engine/attack.h"
#include "engine/board.h"
#include "engine/fen.h"

/*
This conditions will add in the future:
    GameStatus_DRAW_THREEFOLD_REPETITION,
    GameStatus_DRAW_INSUFFICIENT_MATERIAL,
    GameStatus_DRAW_AGREEMENT
 */
static void update_status(Game *game)
{
    MoveList list = {.count = 0};
    movelist_legal(&game->board, &list);

    if (list.count == 0)
    {
        if (in_check(&game->board, game->board.side_to_move))
            game->status = GameStatus_CHECKMATE;
        else
            game->status = GameStatus_STALEMATE;
    }
    else if (game->board.halfmove_clock >= 100)
        game->status = GameStatus_DRAW_FIFTY_MOVE_RULE;
    else
        game->status = GameStatus_ONGOING;
}

const char *game_error_str(enum GameError error)
{
    switch (error)
    {
    case GameError_OK:
        return "OK";
    case GameError_BAD_FEN:
        return "Invalid FEN";
    case GameError_BAD_MOVE:
        return "Illegal Move";
    case GameError_GAME_OVER:
        return "Game is over";
    case GameError_BUFFER_TOO_SMALL:
        return "Buffer is too small";
    case GameError_NULL_ARG:
        return "Arg cannot be null";
    // add new error types here
    // code
    case GameError_UNEXPECTED_ERROR:
        return "There is unexpected error, please reload";
    }
    return "Unknown error";
}

enum GameError game_reset(Game *game)
{
    if (game == NULL)
        return GameError_NULL_ARG;
    board_reset(&game->board);
    update_status(game);

    return GameError_OK;
}

enum GameError game_load_fen(Game *game, const char *fen)
{
    if (game == NULL || fen == NULL)
        return GameError_NULL_ARG;
    Game temp = *game;
    enum FenError fen_err = fen_parse(&temp.board, fen);

    if (fen_err == FenError_OK)
    {
        update_status(&temp);
        *game = temp;
        return GameError_OK;
    }
    else
        return GameError_BAD_FEN;
}

enum GameError game_get_fen(const Game *game, char *out, const size_t out_size)
{
    if (game == NULL || out == NULL)
        return GameError_NULL_ARG;
    char temp[MIN_FEN_BUFFER];
    enum FenError fen_err = fen_format(&game->board, temp);

    if (fen_err != FenError_OK)
        return GameError_UNEXPECTED_ERROR;

    if (strlen(temp) + 1 > out_size)
        return GameError_BUFFER_TOO_SMALL;

    memcpy(out, temp, strlen(temp) + 1);
    return GameError_OK;
}

enum GameError game_make_move(Game *game, const char *move_uci)
{
    if (game == NULL || move_uci == NULL)
        return GameError_NULL_ARG;

    if (game->status != GameStatus_ONGOING)
        return GameError_GAME_OVER;

    MoveList legal_moves = {.count = 0};
    movelist_legal(&game->board, &legal_moves);
    Undo undo;

    for (int i = 0; i < legal_moves.count; i++)
    {
        char crnt_move[MOVE_UCI_SIZE];
        move_to_uci(legal_moves.moves[i], crnt_move);
        if (strcmp(move_uci, crnt_move) == 0)
        {
            move_make(&game->board, legal_moves.moves[i], &undo);
            update_status(game);
            return GameError_OK;
        }
    }
    return GameError_BAD_MOVE;
}

enum GameError game_get_moves(const Game *game,
                              char (*out)[MOVE_UCI_SIZE],
                              size_t capacity,
                              int *count)
{
    if (game == NULL || out == NULL || count == NULL)
        return GameError_NULL_ARG;

    MoveList movelist = {.count = 0};
    movelist_legal(&game->board, &movelist);
    *count = movelist.count;

    if (*count < 0 || (size_t)(*count) > capacity)
        return GameError_BUFFER_TOO_SMALL;

    for (int i = 0; i < movelist.count; i++)
    {
        move_to_uci(movelist.moves[i], out[i]);
    }
    return GameError_OK;
}

enum GameStatus game_get_status(const Game *game)
{
    if (game == NULL)
        return GameStatus_INVALID;

    return game->status;
}

size_t game_get_size(void)
{
    return sizeof(Game);
}