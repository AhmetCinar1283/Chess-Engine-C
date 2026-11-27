#include <stdio.h>

#define SQUARE_COUNT 64
enum Piece
{
    Piece_EMPTY = 0,
    Piece_PAWN = 1,
    Piece_KNIGHT = 2,
    Piece_BISHOP = 3,
    Piece_ROOK = 4,
    Piece_QUEEN = 5,
    Piece_KING = 6
};
enum Color
{
    Color_WHITE = 0,
    Color_BLACK = 1
};

char turn_to_FEN_character(enum Piece piece_type, enum Color piece_color);

int main(void)
{
    char fen_char = turn_to_FEN_character(Piece_PAWN, Color_WHITE);
    printf("FEN character for white pawn: %c\n", fen_char);
    return 0;
}

char turn_to_FEN_character(enum Piece piece_type, enum Color piece_color)
{
    switch (piece_type)
    {
    case Piece_PAWN:
        return (piece_color == Color_WHITE) ? 'P' : 'p';
    case Piece_KNIGHT:
        return (piece_color == Color_WHITE) ? 'N' : 'n';
    case Piece_BISHOP:
        return (piece_color == Color_WHITE) ? 'B' : 'b';
    case Piece_ROOK:
        return (piece_color == Color_WHITE) ? 'R' : 'r';
    case Piece_QUEEN:
        return (piece_color == Color_WHITE) ? 'Q' : 'q';
    case Piece_KING:
        return (piece_color == Color_WHITE) ? 'K' : 'k';
    default:
        return '.';
    }
}