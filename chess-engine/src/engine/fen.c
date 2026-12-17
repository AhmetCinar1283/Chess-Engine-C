#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdbool.h>

#include "engine/fen.h"
#include "engine/board.h"
#include "engine/attack.h"

static bool str_to_int(const char *str, int *number, int max_val);
static bool is_empty_str(char character);

enum FenError fen_format(const Board *board, char *fen_str)
{
    // 1. BOARD
    if (fen_str == NULL || board == NULL)
    {
        return FenError_NULL_ARG;
        ;
    }

    // write index
    int poss = 0;

    for (int rank = BOARD_H - 1; rank >= 0; rank--)
    {
        for (int file = 0; file < BOARD_W; file++)
        {
            int sq_i = square_index(file, rank);
            enum Color p_color = piece_color(board->squares[sq_i]);
            enum PieceType p_type = piece_type(board->squares[sq_i]);

            fen_str[poss++] = fen_char_from_piece(p_type, p_color);
        }
        if (rank != 0)
        {
            fen_str[poss++] = '/';
        }
    }

    fen_str[poss] = '\0';

    int empty_count = 0;
    poss = 0;
    int fen_len = strlen(fen_str);
    for (int i = 0; i < fen_len; i++)
    {
        if (fen_str[i] == '.')
        {
            empty_count++;
        }
        else
        {
            if (empty_count > 0)
            {
                fen_str[poss++] = '0' + empty_count;
                empty_count = 0;
            }
            fen_str[poss++] = fen_str[i];
        }
    }
    if (empty_count > 0)
    {
        fen_str[poss++] = '0' + empty_count;
    }

    // side_to_move
    fen_str[poss++] = ' ';
    if (board->side_to_move == Color_WHITE)
    {
        fen_str[poss++] = 'w';
    }
    else if (board->side_to_move == Color_BLACK)
    {
        fen_str[poss++] = 'b';
    }
    else
    {
        return FenError_SIDE;
    }
    fen_str[poss++] = ' ';

    // castles
    bool added_castle = false;
    if (board->castling_rights & CASTLE_W_OO)
    {
        fen_str[poss++] = 'K';
        added_castle = true;
    }
    if (board->castling_rights & CASTLE_W_OOO)
    {
        fen_str[poss++] = 'Q';
        added_castle = true;
    }
    if (board->castling_rights & CASTLE_B_OO)
    {
        fen_str[poss++] = 'k';
        added_castle = true;
    }
    if (board->castling_rights & CASTLE_B_OOO)
    {
        fen_str[poss++] = 'q';
        added_castle = true;
    }
    if (!added_castle)
    {
        fen_str[poss++] = '-';
    }
    fen_str[poss++] = ' ';

    // en_passant
    if (board->en_passant_sq == NO_SQUARE)
    {
        fen_str[poss++] = '-';
    }
    else
    {
        char sq_name[3];
        if (square_to_name(board->en_passant_sq, sq_name) == NULL)
        {
            return FenError_EN_PASSANT;
        }
        fen_str[poss++] = sq_name[0];
        fen_str[poss++] = sq_name[1];
    }
    fen_str[poss++] = ' ';

    // moves
    if (board->fullmove_number <= 0)
    {
        return FenError_COUNTERS;
    }
    char halfmove_str[6];
    char fullmove_str[6];
    snprintf(halfmove_str, sizeof(halfmove_str), "%d", board->halfmove_clock);
    snprintf(fullmove_str, sizeof(fullmove_str), "%d", board->fullmove_number);

    for (int i = 0; halfmove_str[i] != '\0'; i++)
    {
        fen_str[poss++] = halfmove_str[i];
    }
    fen_str[poss++] = ' ';
    for (int i = 0; fullmove_str[i] != '\0'; i++)
    {
        fen_str[poss++] = fullmove_str[i];
    }

    fen_str[poss] = '\0';

    return FenError_OK;
}

enum FenError fen_parse(Board *board, const char *fen)
{
    if (board == NULL || fen == NULL)
    {
        return FenError_NULL_ARG;
    }

    // Board
    Board temp = *board;
    int fen_len = strlen(fen);

    int file = 0;
    int rank = 7;

    int i = 0;
    while (fen[i] != ' ' && i < fen_len)
    {

        // if a '/'
        if (fen[i] == '/')
        {
            if (file != BOARD_W || rank < 0)
            {
                return FenError_PLACEMENT;
            }
            file = 0;
            rank -= 1;
            if (rank < 0)
            {
                return FenError_PLACEMENT;
            }
        }

        // if a number
        else if (fen[i] > '0' && fen[i] < '9')
        {
            int empty_count = fen[i] - '0';
            if ((file + empty_count) > BOARD_W)
            {
                return FenError_PLACEMENT;
            }

            for (int j = 0; j < empty_count; j++)
            {
                temp.squares[square_index(file + j, rank)] = PieceType_EMPTY;
            }

            file += empty_count;
        }

        // if a piece
        else
        {
            if (file >= BOARD_W)
            {
                return FenError_PLACEMENT;
            }
            int piece = fen_piece_from_char(fen[i]);
            if (piece != PieceType_INVALID && piece != PieceType_EMPTY)
            {
                int piece_i = square_index(file, rank);
                temp.squares[piece_i] = piece;
                file += 1;
            }
            else
            {
                return FenError_PLACEMENT;
            }
        }

        i++;
    }
    if (file != BOARD_W || rank != 0)
    {
        return FenError_PLACEMENT;
    }

    if (!is_empty_str(fen[i]))
    {
        return FenError_FIELDS;
    };

    // 2. side_to_move
    int side = fen[++i];
    if (side == 'w')
    {
        temp.side_to_move = Color_WHITE;
    }
    else if (side == 'b')
    {
        temp.side_to_move = Color_BLACK;
    }
    else
    {
        return FenError_SIDE;
    }
    ++i;
    if (!is_empty_str(fen[i]))
    {
        return FenError_FIELDS;
    };
    ++i;

    // 3. castling_rights
    temp.castling_rights = 0;
    while (fen[i] != ' ' && i < fen_len)
    {
        if (fen[i] == '-')
        {
        }
        else if (fen[i] == 'K')
        {
            if (
                temp.squares[square_from_name("e1")] == PieceType_KING * Color_WHITE &&
                temp.squares[square_from_name("h1")] == PieceType_ROOK * Color_WHITE)
                temp.castling_rights |= CASTLE_W_OO;
            else
                return FenError_CASTLING;
        }
        else if (fen[i] == 'Q')
        {
            if (
                temp.squares[square_from_name("e1")] == PieceType_KING * Color_WHITE &&
                temp.squares[square_from_name("a1")] == PieceType_ROOK * Color_WHITE)
                temp.castling_rights |= CASTLE_W_OOO;
            else
                return FenError_CASTLING;
        }
        else if (fen[i] == 'k')
        {
            if (temp.squares[square_from_name("e8")] == PieceType_KING * Color_BLACK &&
                temp.squares[square_from_name("h8")] == PieceType_ROOK * Color_BLACK)
                temp.castling_rights |= CASTLE_B_OO;
            else
                return FenError_CASTLING;
        }
        else if (fen[i] == 'q')
        {
            if (
                temp.squares[square_from_name("e8")] == PieceType_KING * Color_BLACK &&
                temp.squares[square_from_name("a8")] == PieceType_ROOK * Color_BLACK)
                temp.castling_rights |= CASTLE_B_OOO;
            else
                return FenError_CASTLING;
        }
        else
        {
            return FenError_CASTLING;
        }
        i++;
    }
    if (!is_empty_str(fen[i]))
    {
        return FenError_FIELDS;
    };

    // 4. en_passant_sq
    if (i < fen_len - 3 && fen[++i] == '-')
    {
        temp.en_passant_sq = NO_SQUARE;
    }
    else
    {
        char sq_name[3] = {fen[i], fen[i + 1], '\0'};
        int en_psnt_sq = square_from_name(sq_name);
        int enpsnt_rank = square_rank(en_psnt_sq);

        // index and rank control
        if (en_psnt_sq < 0 || en_psnt_sq >= SQUARE_COUNT ||
            (temp.side_to_move == Color_WHITE && enpsnt_rank != 5) ||
            (temp.side_to_move == Color_BLACK && enpsnt_rank != 2))
            return FenError_EN_PASSANT;

        // square control
        int enpsnt_target_sq = temp.side_to_move == Color_WHITE ? en_psnt_sq - BOARD_W : en_psnt_sq + BOARD_W;
        if (enpsnt_target_sq < 0 || enpsnt_target_sq >= SQUARE_COUNT ||
            temp.squares[en_psnt_sq] != PieceType_EMPTY ||
            temp.squares[enpsnt_target_sq] != -PieceType_PAWN * temp.side_to_move)
            return FenError_EN_PASSANT;
        temp.en_passant_sq = en_psnt_sq;
        i++;
    }
    i++;
    if (!is_empty_str(fen[i]))
    {
        return FenError_FIELDS;
    };
    i++;

    // 5. halfmove_clock
    int half_move = 0;
    bool hm_result = str_to_int(&fen[i], &half_move, UINT16_MAX);

    while (fen[i] >= '0' && fen[i] <= '9')
    {
        i++;
    }
    if (hm_result == false)
    {
        return FenError_COUNTERS;
    }
    temp.halfmove_clock = half_move;
    if (!is_empty_str(fen[i]))
    {
        return FenError_FIELDS;
    };
    i++;

    // 6. fullmove_number
    int full_move = 0;
    bool fm_result = str_to_int(&fen[i], &full_move, UINT16_MAX);

    while (fen[i] >= '0' && fen[i] <= '9')
    {
        i++;
    }
    if (fm_result == false || full_move == 0)
    {
        return FenError_COUNTERS;
    }
    temp.fullmove_number = full_move;

    if (fen[i] != '\0')
    {
        return FenError_FIELDS;
    }

    // Positional Controls
    int8_t w_king_idx = NO_SQUARE;
    int8_t b_king_idx = NO_SQUARE;

    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        int8_t piece = temp.squares[i];
        if (piece_type(piece) == PieceType_KING)
        {
            enum Color clr = piece_color(piece);
            if (clr == Color_WHITE)
            {
                if (w_king_idx != NO_SQUARE)
                    return FenError_POSITIONAL;
                w_king_idx = i;
            }
            else
            {
                if (b_king_idx != NO_SQUARE)
                    return FenError_POSITIONAL;
                b_king_idx = i;
            }
        }
    }
    // if opponents's king is under attack
    if (w_king_idx == NO_SQUARE ||
        b_king_idx == NO_SQUARE ||
        is_square_attacked(&temp,
                           temp.side_to_move == Color_WHITE
                               ? b_king_idx
                               : w_king_idx,
                           -temp.side_to_move))
        return FenError_POSITIONAL;

    *board = temp;
    return FenError_OK;
}

char fen_char_from_piece(enum PieceType piece_type, enum Color piece_clr)
{
    char fen;

    switch (piece_type)
    {
    case PieceType_PAWN:
        fen = FenChar_PAWN;
        break;
    case PieceType_KNIGHT:
        fen = FenChar_KNIGHT;
        break;
    case PieceType_BISHOP:
        fen = FenChar_BISHOP;
        break;
    case PieceType_ROOK:
        fen = FenChar_ROOK;
        break;
    case PieceType_QUEEN:
        fen = FenChar_QUEEN;
        break;
    case PieceType_KING:
        fen = FenChar_KING;
        break;
    case PieceType_EMPTY:
        return FenChar_EMPTY;
    default:
        return FenChar_INVALID;
    }

    switch (piece_clr)
    {
    case Color_WHITE:
        return toupper((unsigned char)fen);
    case Color_BLACK:
        return fen;
    default:
        return FenChar_INVALID;
    }
}

int fen_piece_from_char(char str)
{
    enum Color color = isupper((unsigned char)str)
                           ? Color_WHITE
                           : Color_BLACK;

    switch (tolower((unsigned char)str))
    {
    case FenChar_PAWN:
        return (int)(PieceType_PAWN * color);
    case FenChar_KNIGHT:
        return (int)(PieceType_KNIGHT * color);
    case FenChar_BISHOP:
        return (int)(PieceType_BISHOP * color);
    case FenChar_ROOK:
        return (int)(PieceType_ROOK * color);
    case FenChar_QUEEN:
        return (int)(PieceType_QUEEN * color);
    case FenChar_KING:
        return (int)(PieceType_KING * color);
    case FenChar_EMPTY:
        return (int)(PieceType_EMPTY);
    default:
        return (int)(PieceType_INVALID);
    }
}

static bool str_to_int(const char *str, int *number, int max_val)
{
    if (!str || !number || max_val < 0)
    {
        return false;
    }

    int i = 0;
    int result = 0;

    while (str[i] >= '0' && str[i] <= '9')
    {
        int digit = str[i] - '0';

        if (result > (max_val - digit) / 10)
        {
            return false;
        }
        result = result * 10 + digit;
        i++;
    }

    if (i == 0)
    {
        return false;
    }

    *number = result;
    return true;
}

static bool is_empty_str(char character)
{
    return character == ' ';
}