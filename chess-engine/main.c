#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define SQUARE_COUNT 64

enum PieceType
{
    PieceType_EMPTY = 0,
    PieceType_PAWN = 1,
    PieceType_KNIGHT = 2,
    PieceType_BISHOP = 3,
    PieceType_ROOK = 4,
    PieceType_QUEEN = 5,
    PieceType_KING = 6
};
enum Color
{
    Color_NONE = 0,
    Color_WHITE = 1,
    Color_BLACK = -1
};

typedef struct Board
{
    int8_t brd_int[64];
    int brd_direction;
    int turn;
} Board;

char turn_to_FEN_character(enum PieceType piece_type, enum Color piece_color);
void get_start_position(int8_t *board);
void print_board(int8_t *board, char *brd_str, int direction);
void FEN_board(int8_t *brd_int, char *fen_str);
void turn_board(const int8_t *board, int8_t *out_board, int direction);

int main(void)
{
    Board board = {0};
    board.brd_direction = 1;
    board.turn = 1;

    char fen_str[72] = {0};
    char brd_str[72] = {0};

    get_start_position(board.brd_int);
    print_board(board.brd_int, brd_str, board.brd_direction);

    FEN_board(board.brd_int, fen_str);
    printf("\nFEN: %s\n", fen_str);
    return 0;
}

void get_start_position(int8_t *brd_int)
{
    brd_int[0] = PieceType_ROOK * Color_WHITE;
    brd_int[1] = PieceType_KNIGHT * Color_WHITE;
    brd_int[2] = PieceType_BISHOP * Color_WHITE;
    brd_int[3] = PieceType_QUEEN * Color_WHITE;
    brd_int[4] = PieceType_KING * Color_WHITE;
    brd_int[5] = PieceType_BISHOP * Color_WHITE;
    brd_int[6] = PieceType_KNIGHT * Color_WHITE;
    brd_int[7] = PieceType_ROOK * Color_WHITE;
    brd_int[8] = PieceType_PAWN * Color_WHITE;
    brd_int[9] = PieceType_PAWN * Color_WHITE;
    brd_int[10] = PieceType_PAWN * Color_WHITE;
    brd_int[11] = PieceType_PAWN * Color_WHITE;
    brd_int[12] = PieceType_PAWN * Color_WHITE;
    brd_int[13] = PieceType_PAWN * Color_WHITE;
    brd_int[14] = PieceType_PAWN * Color_WHITE;
    brd_int[15] = PieceType_PAWN * Color_WHITE;

    brd_int[48] = PieceType_PAWN * Color_BLACK;
    brd_int[49] = PieceType_PAWN * Color_BLACK;
    brd_int[50] = PieceType_PAWN * Color_BLACK;
    brd_int[51] = PieceType_PAWN * Color_BLACK;
    brd_int[52] = PieceType_PAWN * Color_BLACK;
    brd_int[53] = PieceType_PAWN * Color_BLACK;
    brd_int[54] = PieceType_PAWN * Color_BLACK;
    brd_int[55] = PieceType_PAWN * Color_BLACK;
    brd_int[56] = PieceType_ROOK * Color_BLACK;
    brd_int[57] = PieceType_KNIGHT * Color_BLACK;
    brd_int[58] = PieceType_BISHOP * Color_BLACK;
    brd_int[59] = PieceType_QUEEN * Color_BLACK;
    brd_int[60] = PieceType_KING * Color_BLACK;
    brd_int[61] = PieceType_BISHOP * Color_BLACK;
    brd_int[62] = PieceType_KNIGHT * Color_BLACK;
    brd_int[63] = PieceType_ROOK * Color_BLACK;
}

void print_board(int8_t *brd_int, char *brd_str, int direction)
{
    direction = direction == 1 || direction == -1 ? direction : 1;
    int poss = 0;
    int8_t directed_board[SQUARE_COUNT];
    turn_board(brd_int, directed_board, direction);

    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        enum Color piece_color = (directed_board[i] > 0) ? Color_WHITE : (directed_board[i] < 0) ? Color_BLACK
                                                                                   : Color_NONE;
        enum PieceType piece_type = abs(directed_board[i]);
        brd_str[poss++] = turn_to_FEN_character(piece_type, piece_color);
        if ((i + 1) % 8 == 0 && i != SQUARE_COUNT - 1)
        {
            brd_str[poss++] = '\n';
        }
    }
    brd_str[poss] = '\0';
    printf("%s\n", brd_str);
}

void FEN_board(int8_t *brd_int, char *fen_str)
{
    if (fen_str == NULL)
    {
        return;
    }

    int8_t directed_board[SQUARE_COUNT];
    turn_board(brd_int, directed_board, 1);

    int poss = 0;

    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        enum Color piece_color = (directed_board[i] > 0) ? Color_WHITE : (directed_board[i] < 0) ? Color_BLACK
                                                                                                 : Color_NONE;
        enum PieceType piece_type = abs(directed_board[i]);

        fen_str[poss++] = turn_to_FEN_character(piece_type, piece_color);
        if ((i + 1) % 8 == 0 && i != SQUARE_COUNT - 1)
        {
            fen_str[poss++] = '/';
        }
    }

    printf("half_fen: %s", fen_str);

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

    fen_str[poss] = '\0';
}

char turn_to_FEN_character(enum PieceType piece_type, enum Color piece_color)
{
    switch (piece_type)
    {
    case PieceType_PAWN:
        return (piece_color == Color_WHITE) ? 'P' : 'p';
    case PieceType_KNIGHT:
        return (piece_color == Color_WHITE) ? 'N' : 'n';
    case PieceType_BISHOP:
        return (piece_color == Color_WHITE) ? 'B' : 'b';
    case PieceType_ROOK:
        return (piece_color == Color_WHITE) ? 'R' : 'r';
    case PieceType_QUEEN:
        return (piece_color == Color_WHITE) ? 'Q' : 'q';
    case PieceType_KING:
        return (piece_color == Color_WHITE) ? 'K' : 'k';
    case PieceType_EMPTY:
        return '.';
    }
    return '?';
}

void turn_board(const int8_t *board, int8_t *out_board, int direction)
{
    if (board == NULL || out_board == NULL)
    {
        return;
    }

    if (direction == -1)
    {
        memcpy(out_board, board, SQUARE_COUNT * sizeof(int8_t));
    }
    else if (direction == 1)
    {
        for (int i = 0; i < SQUARE_COUNT; i++)
        {
            out_board[i] = board[SQUARE_COUNT - 1 - i];
        }
    }
}