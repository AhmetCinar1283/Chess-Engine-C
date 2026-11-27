#include <stdio.h>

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
    Color_WHITE = 0,
    Color_BLACK = 1
};

char turn_to_FEN_character(enum PieceType piece_type, enum Color piece_color);

int main(void)
{
    char fen_char = turn_to_FEN_character(PieceType_PAWN, Color_WHITE);
    printf("%c\n", fen_char);
    printf("%c\n", turn_to_FEN_character(PieceType_KNIGHT, Color_BLACK));
    printf("%c\n", turn_to_FEN_character(PieceType_BISHOP, Color_WHITE));
    printf("%c\n", turn_to_FEN_character(PieceType_ROOK, Color_BLACK));
    printf("%c\n", turn_to_FEN_character(PieceType_QUEEN, Color_WHITE));
    printf("%c\n", turn_to_FEN_character(PieceType_KING, Color_BLACK));
    return 0;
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
    default:
        return '?';
    }
}