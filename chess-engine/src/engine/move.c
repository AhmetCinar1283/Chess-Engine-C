#include "engine/move.h"
#include "engine/fen.h"

#include <stdlib.h>
#include <string.h>
#include <assert.h>

void move_make(Board *board, const Move move, Undo *undo)
{
    bool is_normal_capture = (move.flag & MoveFlag_CAPTURE) && !(move.flag & MoveFlag_EN_PASSANT);

    // Valid square index (0..63)
    assert(move.from_square < SQUARE_COUNT && move.to_square < SQUARE_COUNT);
    assert(move.from_square >= 0 && move.to_square >= 0);

    // Normal capture -> target square must NOT be empty
    assert(!is_normal_capture || board->squares[move.to_square] != PieceType_EMPTY);

    // Not normal capture (MOVE, CASTLE, DOUBLE_PUSH, EN_PASSANT) -> target square must be empty
    assert(is_normal_capture || board->squares[move.to_square] == PieceType_EMPTY);

    // 1.1 set undo with certain values
    //      halfmove_clock, castling_rights,
    //      en_passant_sq
    //
    //      set default values (we will change according to move.flag):
    //      capture_sq=NO_SQUARE, capture_piece=EMPTY

    undo->halfmove_clock = board->halfmove_clock;
    undo->castling_rights = board->castling_rights;
    undo->en_passant_sq = board->en_passant_sq;

    undo->capture_sq = NO_SQUARE;
    undo->capture_piece = PieceType_EMPTY;

    // 1.2.1 set board with certain values
    //      if board.side_to_move == BLACK:
    //          board.fullmove_number+=1,

    //      set default values (will change according to move.flag)
    //      en_passant_sq=NO_SQUARE

    //      DONT (bottom use this values, update at the end)
    //          squares[from], squares[to] (*promotion),
    //          castle_rights (and rook's position if have castle)
    if (board->side_to_move == Color_BLACK)
        board->fullmove_number += 1;
    board->en_passant_sq = NO_SQUARE;

    // 1.2.2 set board.halfmove_clock
    // if board.squares[from] == pawn OR flag.capture:
    //      board.halfmove_clock=0
    // else:
    //      board.halfmove_clock+=1
    if (piece_type(board->squares[move.from_square]) == PieceType_PAWN ||
        move.flag & MoveFlag_CAPTURE)
        board->halfmove_clock = 0;
    else
        board->halfmove_clock += 1;

    // 2.1 special conditions
    // if _DOUBLE_PUSH:
    //      pawn_skipped_sq = side == WHITE ? to_sq - WIDTH : to_sq + WIDTH
    //      board.en_passant_sq=pawn_skipped_sq
    if (move.flag & MoveFlag_DOUBLE_PUSH)
    {
        uint8_t pawn_skipped_sq = board->side_to_move == Color_WHITE
                                      ? move.to_square - BOARD_W
                                      : move.to_square + BOARD_W;
        board->en_passant_sq = pawn_skipped_sq;
    }
    // if _normal_capture:
    //      undo.capture_sq= move.to_square
    //      undo.capture_piece= board.squares[move.to_square]
    else if (is_normal_capture)
    {
        undo->capture_sq = move.to_square;
        undo->capture_piece = board->squares[move.to_square];
    }
    // if _EN_PASSANT:
    //      captured_pawn_sq = side == WHITE ? to_sq - WIDTH : to_sq + WIDTH
    //      board.squares[captured pawn square] = Empty
    //      undo.captured_sq = captured pawn square
    //      undo.captured_piece board.square[captured pawn square]
    else if (move.flag & MoveFlag_EN_PASSANT)
    {
        uint8_t captured_pawn_sq = board->side_to_move == Color_WHITE
                                       ? move.to_square - BOARD_W
                                       : move.to_square + BOARD_W;
        undo->capture_sq = captured_pawn_sq;
        undo->capture_piece = board->squares[captured_pawn_sq];
        board->squares[captured_pawn_sq] = PieceType_EMPTY;
    }
    // if _CASTLE:
    //      if move.to_square[0] == 'g':
    //          rook moves hx->fx
    //      else:
    //          rook moves ax->dx
    else if (move.flag & MoveFlag_CASTLE)
    {
        int to_file = square_file(move.to_square);
        int to_rank = square_rank(move.to_square);

        if (to_file == BOARD_W - 2)
        {
            board->squares[square_index(BOARD_W - 1, to_rank)] = PieceType_EMPTY;
            board->squares[square_index(BOARD_W - 3, to_rank)] = PieceType_ROOK * board->side_to_move;
        }
        else
        {
            board->squares[square_index(0, to_rank)] = PieceType_EMPTY;
            board->squares[square_index(3, to_rank)] = PieceType_ROOK * board->side_to_move;
        }
    }

    // 3.1 update move and side
    // squares[from], squares[to] (*promotion)
    // side_to_move,
    board->squares[move.to_square] = move.promotion == PieceType_EMPTY
                                         ? board->squares[move.from_square]
                                         : (int8_t)(move.promotion * board->side_to_move);
    board->squares[move.from_square] = PieceType_EMPTY;
    board->side_to_move *= -1;

    // 3.2 update board.castling_rights
    // if have castle rights still:
    //      if white_have:
    //          check e1 == KING * WHITE
    //          if ooo:
    //              check a1 == ROOK * WHITE
    //          if oo:
    //              check h1 == ROOK * WHITE
    //
    //      if black_have:
    //          check e8 == KING * BLACK
    //          if ooo:
    //              check a8 == ROOK * BLACK
    //          if oo:
    //              check h8 == ROOK * BLACK
    if (board->castling_rights != 0)
    {
        if (board->castling_rights & (CASTLE_W_OO | CASTLE_W_OOO))
        {
            if (board->squares[square_from_name("e1")] != PieceType_KING * Color_WHITE)
                board->castling_rights &= ~(CASTLE_W_OO | CASTLE_W_OOO);
            else
            {
                if ((board->castling_rights & CASTLE_W_OOO) &&
                    board->squares[square_from_name("a1")] != PieceType_ROOK * Color_WHITE)
                {
                    board->castling_rights &= ~CASTLE_W_OOO;
                }

                if ((board->castling_rights & CASTLE_W_OO) &&
                    board->squares[square_from_name("h1")] != PieceType_ROOK * Color_WHITE)
                {
                    board->castling_rights &= ~CASTLE_W_OO;
                }
            }
        }

        if (board->castling_rights & (CASTLE_B_OO | CASTLE_B_OOO))
        {
            if (board->squares[square_from_name("e8")] != PieceType_KING * Color_BLACK)
                board->castling_rights &= ~(CASTLE_B_OO | CASTLE_B_OOO);
            else
            {
                if ((board->castling_rights & CASTLE_B_OOO) &&
                    board->squares[square_from_name("a8")] != PieceType_ROOK * Color_BLACK)
                {
                    board->castling_rights &= ~CASTLE_B_OOO;
                }

                if ((board->castling_rights & CASTLE_B_OO) &&
                    board->squares[square_from_name("h8")] != PieceType_ROOK * Color_BLACK)
                {
                    board->castling_rights &= ~CASTLE_B_OO;
                }
            }
        }
    }
}

void move_unmake(Board *board, const Move move, const Undo undo)
{
    board->side_to_move *= -1; // turn side who played

    board->squares[move.from_square] = move.promotion == PieceType_EMPTY
                                           ? board->squares[move.to_square]
                                           : PieceType_PAWN * board->side_to_move;
    board->squares[move.to_square] = PieceType_EMPTY;

    board->halfmove_clock = undo.halfmove_clock;
    board->fullmove_number -= board->side_to_move == Color_BLACK ? 1 : 0;
    board->castling_rights = undo.castling_rights;
    board->en_passant_sq = undo.en_passant_sq;

    if (undo.capture_sq != NO_SQUARE)
        board->squares[undo.capture_sq] = undo.capture_piece;

    if (move.flag & MoveFlag_CASTLE)
    {
        int moveto_file = square_file(move.to_square);
        int moveto_rank = square_rank(move.to_square);
        if (moveto_file == 2)
        {
            board->squares[square_index(3, moveto_rank)] = PieceType_EMPTY;
            board->squares[square_index(0, moveto_rank)] = PieceType_ROOK * board->side_to_move;
        }
        else
        {
            board->squares[square_index(5, moveto_rank)] = PieceType_EMPTY;
            board->squares[square_index(7, moveto_rank)] = PieceType_ROOK * board->side_to_move;
        }
    }
}

char *move_to_uci(Move move, char *out)
{
    char sq1[3];
    char sq2[3];

    char *sq1_out = square_to_name(move.from_square, sq1);
    char *sq2_out = square_to_name(move.to_square, sq2);
    if (sq1_out == NULL || sq2_out == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < 2; i++)
    {
        out[i] = sq1[i];
        out[i + 2] = sq2[i];
    }

    if (
        move.promotion == PieceType_QUEEN ||
        move.promotion == PieceType_ROOK ||
        move.promotion == PieceType_BISHOP ||
        move.promotion == PieceType_KNIGHT)
    {
        out[4] = fen_char_from_piece(move.promotion, Color_BLACK);
        out[5] = '\0';
    }
    else if (move.promotion == PieceType_EMPTY)
    {
        out[4] = '\0';
    }
    else
    {
        return NULL;
    }

    return out;
}