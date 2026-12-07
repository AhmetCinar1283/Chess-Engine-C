#include <assert.h>
#include <string.h>

#include "engine/movegen.h"

static const int moverules_of_king[8][2] = {
    {-1, -1},
    {-1, 0},
    {-1, 1},
    {0, -1},
    {0, 1},
    {1, -1},
    {1, 0},
    {1, 1},
};

static const int moverules_of_knight[8][2] = {
    {-2, 1},
    {-1, 2},
    {1, 2},
    {2, 1},
    {2, -1},
    {1, -2},
    {-1, -2},
    {-2, -1},
};

static void move_king_pseudo(const Board *board, MoveList *movelist, int current_sq_idx);
static void move_knight_pseudo(const Board *board, MoveList *movelist, int current_sq_idx);
static void move_pawn_pseudo(const Board *board, MoveList *movelist, int current_sq_idx);
static void add_move(Move *move, MoveList *movelist);

void movelist_pseudo(const Board *board, MoveList *movelist)
{
    memset(movelist, 0, sizeof(*movelist));
    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        switch (board->squares[i] * board->side_to_move)
        {
        case PieceType_KING:
            move_king_pseudo(board, movelist, i);
            break;

        case PieceType_KNIGHT:
            move_knight_pseudo(board, movelist, i);
            break;

        case PieceType_PAWN:
            move_pawn_pseudo(board, movelist, i);
            break;

        default:
            break;
        }
    }
}

static void move_king_pseudo(const Board *board, MoveList *movelist, int current_sq_idx)
{
    int len_rules = sizeof(moverules_of_king) / sizeof(moverules_of_king[0]);
    for (int i = 0; i < len_rules; i++)
    {
        int current_file = square_file(current_sq_idx);
        int current_rank = square_rank(current_sq_idx);
        int target_file = current_file + moverules_of_king[i][0];
        int target_rank = current_rank + moverules_of_king[i][1];

        if (target_file < 0 || target_file >= BOARD_W ||
            target_rank < 0 || target_rank >= BOARD_H)
            continue;

        int target_sq_idx = square_index(target_file, target_rank);
        int target_sq = board->squares[target_sq_idx];

        if (target_sq * board->side_to_move > 0)
            continue;

        enum MoveFlags flag = target_sq != 0 ? MoveFlag_CAPTURE : MoveFlag_MOVE;
        Move new_move = {
            .from_square = current_sq_idx,
            .to_square = target_sq_idx,
            .promotion = PieceType_EMPTY,
            .flag = flag};
        add_move(&new_move, movelist);
    }
}

static void move_knight_pseudo(const Board *board, MoveList *movelist, int current_sq_idx)
{
    int len_rules = sizeof(moverules_of_knight) / sizeof(moverules_of_knight[0]);
    for (int i = 0; i < len_rules; i++)
    {
        int current_file = square_file(current_sq_idx);
        int current_rank = square_rank(current_sq_idx);
        int target_file = current_file + moverules_of_knight[i][0];
        int target_rank = current_rank + moverules_of_knight[i][1];

        if (target_file < 0 || target_file >= BOARD_W ||
            target_rank < 0 || target_rank >= BOARD_H)
            continue;

        int target_sq_idx = square_index(target_file, target_rank);
        int target_sq = board->squares[target_sq_idx];

        if (target_sq * board->side_to_move > 0)
            continue;

        enum MoveFlags flag = target_sq != 0 ? MoveFlag_CAPTURE : MoveFlag_MOVE;
        Move new_move = {
            .from_square = current_sq_idx,
            .to_square = target_sq_idx,
            .promotion = PieceType_EMPTY,
            .flag = flag};
        add_move(&new_move, movelist);
    };
}

static void move_pawn_pseudo(const Board *board, MoveList *movelist, int current_sq_idx)
{
    bool add_duble_move = true;
    bool add_lcross_move = true;
    bool add_rcross_move = true;

    // one move
    int delta_rank = board->side_to_move;

    int current_file = square_file(current_sq_idx);
    int current_rank = square_rank(current_sq_idx);
    int target_file = current_file;
    int target_rank = current_rank + delta_rank;

    if (target_rank < 0 || target_rank >= BOARD_H ||
        target_file < 0 || target_file >= BOARD_W)
    {
        add_duble_move = false;
        add_lcross_move = false;
        add_lcross_move = false;
    }
    else
    {
        int target_sq_idx = square_index(target_file, target_rank);
        int target_sq = board->squares[target_sq_idx];

        if (target_sq == 0)
        {
            Move move = {
                .from_square = current_sq_idx,
                .to_square = target_sq_idx,
                .flag = MoveFlag_MOVE,
                .promotion = PieceType_EMPTY,
            };
            add_move(&move, movelist);
        }
        else
            add_duble_move = false;
    }

    // cross capture
    if (add_lcross_move)
    {
        int lcross_target_file = target_file - 1;
        if (lcross_target_file < 0 || lcross_target_file >= BOARD_W)
            add_lcross_move = false;

        int lcross_target_sq_idx = square_index(lcross_target_file, target_rank);
        int lcross_target_sq = board->squares[lcross_target_sq_idx];
        if (lcross_target_sq * board->side_to_move >= 0)
            add_lcross_move = false;

        Move move = {
            .from_square = current_sq_idx,
            .to_square = lcross_target_sq_idx,
            .promotion = PieceType_EMPTY,
            .flag = MoveFlag_CAPTURE,
        };
        add_move(&move, movelist);
    }

    if (add_rcross_move)
    {
        int rcross_target_file = target_file + 1;
        if (rcross_target_file >= BOARD_W || rcross_target_file < 0)
            add_rcross_move = false;

        int rcross_target_sq_idx = square_index(rcross_target_file, target_rank);
        int rcross_target_sq = board->squares[rcross_target_sq_idx];
        if (rcross_target_sq * board->side_to_move >= 0)
            add_rcross_move = false;

        Move move = {
            .from_square = current_sq_idx,
            .to_square = rcross_target_sq_idx,
            .promotion = PieceType_EMPTY,
            .flag = MoveFlag_CAPTURE,
        };
        add_move(&move, movelist);
    }

    // double move
    if (add_duble_move)
    {
        int start_rank = board->side_to_move == Color_WHITE ? Color_WHITE : BOARD_H - 2;
        if ( // if pawn didn't move
            current_rank == start_rank)
        {
            int next_sq = board->squares[square_index(current_file, current_rank + delta_rank)];
            int nextnext_sq_idx = square_index(current_file, current_rank + 2 * delta_rank);
            int nextnext_sq = board->squares[nextnext_sq_idx];

            if (nextnext_sq == 0 && next_sq == 0)
            {
                Move move = {
                    .from_square = current_sq_idx,
                    .to_square = nextnext_sq_idx,
                    .promotion = PieceType_EMPTY,
                    .flag = MoveFlag_DOUBLE_PUSH,
                };
                add_move(&move, movelist);
            }
        }
    }
}

static void add_move(Move *move, MoveList *movelist)
{
    assert((size_t)movelist->count < MAX_MOVE_COUNT);
    movelist->moves[movelist->count++] = *move;
}
