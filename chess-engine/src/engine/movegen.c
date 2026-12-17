#include <assert.h>

#include "engine/movegen.h"
#include "engine/piece_moves.h"
#include "engine/attack.h"

static void move_slider_pseudo(const Board *board, MoveList *movelist, int current_sq_idx, const int8_t (*move_rules)[2], int len_rules);
static void move_const_pseudo(const Board *board, MoveList *movelist, int current_sq_idx, const int8_t (*move_rules)[2], int len_rules);
static void move_pawn_pseudo(const Board *board, MoveList *movelist, int current_sq_idx);
static void move_castles_pseudo(const Board *board, MoveList *movelist, int current_sq_idx);

static void add_pawn_move(MoveList *movelist, int current_sq_idx, int next_sq_idx, enum MoveFlags flag, bool promotion_state);
static void add_move(Move *move, MoveList *movelist);

void movelist_legal(const Board *board, MoveList *movelist)
{
    /**
     * bool is_king_attacked
     * for move in movelist:
     *      1. make move
     *
     *      2. check if it is legal
     *       if (move.flag & CASTLE && is_king_attacked)
     *          illegal
     *      if (move.flag)
     *
     *      4. undo and check next move
     *
     */
    enum Color mover = board->side_to_move;
    int8_t king_idx = find_king(board, mover);
    bool is_king_attacked = is_square_attacked(board, king_idx, mover);
    Undo *undo;

    int n = 0; // index to write movelist.moves
    for (int i = 0; i < movelist->count; i++)
    {
        // before make
        Move move = movelist->moves[i];
        if (move.flag & MoveFlag_CASTLE && !is_king_attacked)
        {
            // check castle squares
            int8_t delta_file = square_file(move.to_square) - square_file(move.from_square) > 0 ? 1 : -1;
            int8_t check_sq_idx = sq_to_sq(move.from_square, delta_file, 0);
            bool is_attacked = false;

            while (check_sq_idx != NO_SQUARE && check_sq_idx != move.to_square)
            {
                if (is_square_attacked(board, check_sq_idx, mover))
                {
                    is_attacked = true;
                    break;
                }
                check_sq_idx = sq_to_sq(check_sq_idx, delta_file, 0);
            }
            if (is_attacked)
                continue;
        }

        move_make(board, move, undo);

        // check if king is under attack
        if (is_square_attacked(board, move.to_square, mover))
            continue;

        unmake_move(board, move, *undo);
        movelist->moves[n++] = move;
    }
    movelist->count = n;
}

void movelist_pseudo(const Board *board, MoveList *movelist)
{
    movelist->count = 0;
    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        switch (board->squares[i] * board->side_to_move)
        {
        case PieceType_KING:
            move_const_pseudo(board, movelist, i, moverules_of_king, sizeof(moverules_of_king) / sizeof(moverules_of_king[0]));
            move_castles_pseudo(board, movelist, i);
            break;

        case PieceType_KNIGHT:
            move_const_pseudo(board, movelist, i, moverules_of_knight, sizeof(moverules_of_knight) / sizeof(moverules_of_knight[0]));
            break;

        case PieceType_ROOK:
            move_slider_pseudo(board, movelist, i, moverules_of_straight, sizeof(moverules_of_straight) / sizeof(moverules_of_straight[0]));
            break;

        case PieceType_BISHOP:
            move_slider_pseudo(board, movelist, i, moverules_of_diagonal, sizeof(moverules_of_diagonal) / sizeof(moverules_of_diagonal[0]));
            break;

        case PieceType_QUEEN:
            move_slider_pseudo(board, movelist, i, moverules_of_diagonal, sizeof(moverules_of_diagonal) / sizeof(moverules_of_diagonal[0]));
            move_slider_pseudo(board, movelist, i, moverules_of_straight, sizeof(moverules_of_straight) / sizeof(moverules_of_straight[0]));
            break;

        case PieceType_PAWN:
            move_pawn_pseudo(board, movelist, i);
            break;

        default:
            break;
        }
    }
}

static void move_const_pseudo(
    const Board *board,
    MoveList *movelist,
    int current_sq_idx,
    const int8_t (*move_rules)[2],
    int len_rules)
{
    int current_file = square_file(current_sq_idx);
    int current_rank = square_rank(current_sq_idx);

    for (int i = 0; i < len_rules; i++)
    {
        int target_file = current_file + move_rules[i][0];
        int target_rank = current_rank + move_rules[i][1];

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

static void move_slider_pseudo(
    const Board *board,
    MoveList *movelist,
    int current_sq_idx,
    const int8_t (*move_rules)[2],
    int len_rules)
{
    int current_file = square_file(current_sq_idx);
    int current_rank = square_rank(current_sq_idx);

    for (int rule_idx = 0; rule_idx < len_rules; rule_idx++)
    {
        int delta_file = move_rules[rule_idx][0];
        int delta_rank = move_rules[rule_idx][1];

        int target_file = current_file;
        int target_rank = current_rank;

        while (true)
        {
            target_file += delta_file;
            target_rank += delta_rank;

            if (target_file < 0 || target_file >= BOARD_W ||
                target_rank < 0 || target_rank >= BOARD_H)
                break;

            int target_sq_idx = square_index(target_file, target_rank);
            int target_sq = board->squares[target_sq_idx];

            int target_relation = target_sq * board->side_to_move;
            if (target_relation > 0)
                break;
            else if (target_relation == 0)
            {
                Move move = {
                    .from_square = (uint8_t)current_sq_idx,
                    .to_square = (uint8_t)target_sq_idx,
                    .promotion = PieceType_EMPTY,
                    .flag = MoveFlag_MOVE,
                };
                add_move(&move, movelist);
            }
            else
            {
                Move move = {
                    .from_square = (uint8_t)current_sq_idx,
                    .to_square = (uint8_t)target_sq_idx,
                    .promotion = PieceType_EMPTY,
                    .flag = MoveFlag_CAPTURE,
                };
                add_move(&move, movelist);
                break;
            }
        }
    }
}

static void move_pawn_pseudo(const Board *board, MoveList *movelist, int current_sq_idx)
{
    bool add_duble_move = true;

    // one move
    int delta_rank = board->side_to_move;

    int current_file = square_file(current_sq_idx);
    int current_rank = square_rank(current_sq_idx);
    int next_sq_file = current_file;
    int next_sq_rank = current_rank + delta_rank;
    bool promotion_state = (board->side_to_move == Color_WHITE &&
                            next_sq_rank == BOARD_H - 1) ||
                           (board->side_to_move == Color_BLACK && next_sq_rank == 0);

    if (next_sq_rank < 0 || next_sq_rank >= BOARD_H)
    {
        return;
    }
    else
    {
        int next_sq_idx = square_index(next_sq_file, next_sq_rank);
        int next_sq = board->squares[next_sq_idx];

        if (next_sq == 0)
        {
            add_pawn_move(movelist,
                          current_sq_idx, next_sq_idx, MoveFlag_MOVE, promotion_state);
        }
        else
            add_duble_move = false;
    }

    // crosses and enpassant (-1 left, 1 right)
    for (int df = -1; df <= 1; df += 2)
    {
        // cross
        int cross_sq_file = current_file + df;
        if (cross_sq_file < 0 || cross_sq_file >= BOARD_W)
            continue;

        int cross_sq_idx = square_index(cross_sq_file, next_sq_rank);
        int cross_sq = board->squares[cross_sq_idx];
        if ((cross_sq * board->side_to_move) < 0)
        {
            add_pawn_move(
                movelist,
                current_sq_idx,
                cross_sq_idx,
                MoveFlag_CAPTURE,
                promotion_state);
        }

        // en passant
        if (board->en_passant_sq != NO_SQUARE)
        {
            // int side_rank = current_rank;
            int side_file = current_file + df;

            if (side_file == square_file(board->en_passant_sq) && next_sq_rank == square_rank(board->en_passant_sq))
            {
                if (cross_sq == PieceType_EMPTY)
                {
                    Move move = {
                        .from_square = current_sq_idx,
                        .to_square = cross_sq_idx,
                        .promotion = PieceType_EMPTY,
                        .flag = MoveFlag_EN_PASSANT | MoveFlag_CAPTURE,
                    };
                    add_move(&move, movelist);
                }
            }
        }
    }

    // double move
    if (add_duble_move)
    {
        int start_rank = board->side_to_move == Color_WHITE ? 1 : BOARD_H - 2;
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

static void add_pawn_move(MoveList *movelist, int current_sq_idx, int next_sq_idx, enum MoveFlags flag, bool promotion_state)
{
    Move move = {
        .from_square = current_sq_idx,
        .to_square = next_sq_idx,
        .flag = flag};
    if (promotion_state)
    {
        for (enum PieceType i = PieceType_KNIGHT; i <= PieceType_QUEEN; i++)
        {
            move.promotion = i;
            add_move(&move, movelist);
        }
    }
    else
    {
        move.promotion = PieceType_EMPTY;
        add_move(&move, movelist);
    }
}

static void move_castles_pseudo(const Board *board, MoveList *movelist, int current_sq_idx)
{
    int current_rank = square_rank(current_sq_idx);
    int current_file = square_file(current_sq_idx);

    uint8_t rights = board->castling_rights;
    bool oo = (board->side_to_move == Color_WHITE)
                  ? (rights & CASTLE_W_OO) != 0
                  : (rights & CASTLE_B_OO) != 0;
    bool ooo = (board->side_to_move == Color_WHITE)
                   ? (rights & CASTLE_W_OOO) != 0
                   : (rights & CASTLE_B_OOO) != 0;

    for (int i = -1; i < 2; i += 2)
    {
        int s_file = current_file + i;
        int ss_file = s_file + i;
        int sss_file = ss_file + i;

        if (sss_file < 0 || sss_file >= BOARD_W)
            return;

        int s_sq_idx = square_index(s_file, current_rank);
        int ss_sq_idx = square_index(ss_file, current_rank);
        int sss_sq_idx = square_index(sss_file, current_rank);

        int s_sq = board->squares[s_sq_idx];
        int ss_sq = board->squares[ss_sq_idx];
        int sss_sq = board->squares[sss_sq_idx];

        if (s_sq != 0 || ss_sq != 0)
            continue;

        if (
            // if have castle right
            i == -1 && sss_sq == 0 && ooo)
        {
            Move move = {
                .from_square = current_sq_idx,
                .to_square = ss_sq_idx,
                .promotion = PieceType_EMPTY,
                .flag = MoveFlag_CASTLE,
            };
            add_move(&move, movelist);
        }

        if (
            i == 1 && oo)
        {
            Move move = {
                .from_square = current_sq_idx,
                .to_square = ss_sq_idx,
                .promotion = PieceType_EMPTY,
                .flag = MoveFlag_CASTLE,
            };
            add_move(&move, movelist);
        }
    }
}

static void add_move(Move *move, MoveList *movelist)
{
    assert((size_t)movelist->count < MAX_MOVE_COUNT);
    movelist->moves[movelist->count++] = *move;
}
