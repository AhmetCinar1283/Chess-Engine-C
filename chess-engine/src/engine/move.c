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

    // Normal capture -> target square must NOT be empty
    assert(!is_normal_capture || board->squares[move.to_square] != PieceType_EMPTY);

    // Not normal capture (MOVE, CASTLE, DOUBLE_PUSH, EN_PASSANT) -> target square must be empty
    assert(is_normal_capture || board->squares[move.to_square] == PieceType_EMPTY);

    /**
     * 1.1 set undo with certain values
     *      halfmove_clock, fullmove_number,
     *      castling_rights, en_passant_sq
     *      
     *      set default values (we will change according to move.flag):
     *      capture_sq=NO_SQUARE, capture_piece=EMPTY
     * 
     * 1.2 set board with certain values
     *      fullmove_number,
     * 
     *      set default values (will change according to move.flag)
     *      en_passant_sq=NO_SQUARE
     *      
     *      DONT (bottom use this values, update at the end)    
     *          squares[from], squares[to] (*promotion),
     * 
     * 1.2.1 set board.castling_rights
     *      if have castle rights still:
     *          if white_have:
     *              check e1
     *              if ooo:
     *                  check a1
     *              if oo:
     *                  check h1
     *          
     *          if black_have:
     *              check e8
     *              if ooo:
     *                  check a8
     *              if oo:
     *                  check h8
     * 
     * 1.2.2 set board.halfmove_clock
     * if board.squares[from] == pawn OR flag.capture:
     *      board.halfmove_clock=0
     * else:
     *      board.halfmove_clock+=1
     * 
     * 
     * 2.1 special conditions
     * if _DOUBLE_PUSH:
     *      pawn_skipped_sq = side == WHITE ? to_sq - WIDTH : to_sq + WIDTH
     *      board.en_passant_sq=()
     * 
     * if _normal_capture:
     *      undo.capture_sq= move.to_square
     *      undo.capture_piece= board.squares[move.to_square]
     * 
     * if _EN_PASSANT:
     *      captured_pawn_sq = side == WHITE ? to_sq - WIDTH : to_sq + WIDTH
     *      board.squares[captured pawn square] = Empty
     *      undo.captured_sq = captured pawn square
     *      undo.captured_piece board.square[captured pawn square]
     * 
     * if _CASTLE:
     *      move rook to
     * 
     * 3 complate and make move
     * squares[from], squares[to] (*promotion)
     * side_to_move, 
     */
}

// void unmake_move(Board *board, const Move move, const Undo undo)
// {
// }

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