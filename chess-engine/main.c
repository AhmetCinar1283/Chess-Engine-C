#include <stdio.h>

#define SQUARE_COUNT 64
enum Piece
{
    EMPTY = 0,
    PAWN = 1,
    KNIGHT = 2,
    BISHOP = 3,
    ROOK = 4,
    QUEEN = 5,
    KING = 6
};
enum Color
{
    WHITE = 0,
    BLACK = 1
};

int turn_FEN_character(enum Piece piece_type, enum Color piece_color);

int main(void)
{
    char fen_char = turn_FEN_character(PAWN, WHITE);
    printf("FEN character for white pawn: %c\n", fen_char);
    return 0;
}

int turn_FEN_character(enum Piece piece_type, enum Color piece_color)
{
    switch (piece_type)
    {
    case PAWN:
        return (piece_color == WHITE) ? 'P' : 'p';
    case KNIGHT:
        return (piece_color == WHITE) ? 'N' : 'n';
    case BISHOP:
        return (piece_color == WHITE) ? 'B' : 'b';
    case ROOK:
        return (piece_color == WHITE) ? 'R' : 'r';
    case QUEEN:
        return (piece_color == WHITE) ? 'Q' : 'q';
    case KING:
        return (piece_color == WHITE) ? 'K' : 'k';
    default:
        return '.';
    }
}