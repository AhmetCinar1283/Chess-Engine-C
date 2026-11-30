#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BOARD_W 8
#define BOARD_H 8
#define SQUARE_COUNT ((BOARD_W) * (BOARD_H))
#define alfabet "abcdefgh"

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
    int play_turn;
} Board;

typedef struct
{
    int brd_direction;
    char fen_str[80];                     // 8 * 8 + 7 max value
    char brd_str[64 + 64 + 56 + 10 + 20]; // Squares + spaces + labels, '\n' and '\0' + safety margin
} Board_Settings;

/**
 * @brief Converts a piece to its FEN character.
 *
 * @param piece_type  Type of the piece, may be PieceType_EMPTY.
 * @param piece_color Color of the piece. Ignored for empty squares.
 * @return Uppercase letter for white, lowercase otherwise,
 *         '.' for an empty square, '?' for an unknown piece type.
 */
char get_FEN_character(enum PieceType piece_type, enum Color piece_color);

/**
 * @brief Sets up the standard chess starting position.
 *
 * Index 0 is a1, index 7 is h1 and index 63 is h8.
 * All 64 squares are overwritten, including the empty ones.
 *
 * @param[out] board Array of at least SQUARE_COUNT elements.
 */
void get_start_position(int8_t *board);

/**
 * @brief Renders the board with file and rank labels and prints it.
 *
 * @param[in]  board     Array of SQUARE_COUNT pieces.
 * @param[out] brd_str   Buffer for the rendered text, at least 182 bytes.
 * @param      direction 1 for white's point of view, -1 for black's.
 */
void print_board(int8_t *board, char *brd_str, int direction);

/**
 * @brief Writes the piece placement field of the FEN notation.
 *
 * Only the first of the six FEN fields is produced.
 *
 * @param[in]  brd_int Array of SQUARE_COUNT pieces.
 * @param[out] fen_str String of FEN about board at least 72 bytes.
 */
void FEN_board(int8_t *brd_int, char *fen_str);

/**
 * @brief Maps an on-screen position to a board index.
 *
 * Screen positions are counted row by row, starting at the top left (0).
 *
 * @param undirected_index Screen position, from 0 to 63.
 * @param direction        1 for white's point of view, any other value for black's.
 * @return Index of the square in the board array.
 */
int get_directed_index_of_piece(int undirected_index, int direction);

/**
 * @brief Gets the color of an encoded piece.
 *
 * @param piece Signed piece value: positive is white, negative is black.
 * @return The color of the piece, Color_NONE for 0.
 */
enum Color get_piece_color(int8_t piece);

/**
 * @brief Gets the type of an encoded piece.
 *
 * The value is not validated.
 *
 * @param piece Signed piece value.
 * @return Absolute value of the piece, interpreted as a PieceType.
 */
enum PieceType get_piece_type(int8_t piece);

int main(void)
{
    Board board = {0};
    board.play_turn = 1;

    Board_Settings brd_settings = {0};
    brd_settings.brd_direction = 1;
    brd_settings.fen_str[0] = '\0';
    brd_settings.brd_str[0] = '\0';

    get_start_position(board.brd_int);
    print_board(board.brd_int, brd_settings.brd_str, brd_settings.brd_direction);
    printf("\n, direction -1:\n");
    print_board(board.brd_int, brd_settings.brd_str, -1);

    FEN_board(board.brd_int, brd_settings.fen_str);
    printf("\nFEN: %s\n", brd_settings.fen_str);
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

    for (int i = 8; i < 16; i++)
    {
        brd_int[i] = PieceType_PAWN * Color_WHITE;
    };

    for (int i = 16; i < 48; i++)
    {
        brd_int[i] = PieceType_EMPTY * Color_NONE;
    };

    for (int i = 48; i < 56; i++)
    {
        brd_int[i] = PieceType_PAWN * Color_BLACK;
    };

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

    int poss = 0; // write position
    int notation_space = 3;
    for (int row_i = 0; row_i < BOARD_H; row_i++)
    {
        for (int col_i = -1; col_i < BOARD_W; col_i++) // 1 column for side notation
        {

            // Add Side Notations
            if (col_i < 0)
            {
                brd_str[poss++] = direction == 1
                                      ? '0' + 8 - row_i
                                      : '0' + row_i + 1;
                for (int i = 0; i < notation_space; i++)
                {
                    brd_str[poss++] = ' ';
                };
            }
            // Write Board
            else
            {
                int undirected_i = row_i * 8 + col_i;
                int piece_i = get_directed_index_of_piece(undirected_i, direction);

                int8_t piece = brd_int[piece_i];
                int p_color = get_piece_color(piece);
                int p_type = get_piece_type(piece);

                char p_fen_character = get_FEN_character(p_type, p_color);

                brd_str[poss++] = p_fen_character;
                brd_str[poss++] = col_i == BOARD_W - 1 ? '\n' : ' ';
            }
        }
    }

    // Add Bottom Notations
    brd_str[poss++] = '\n';
    for (int i = 0; i < notation_space + 1; i++)
    {
        brd_str[poss++] = ' ';
    };

    for (int i = 0; i < BOARD_W; i++)
    {
        brd_str[poss++] = direction == 1
                              ? alfabet[i]
                              : alfabet[7 - i];
        brd_str[poss++] = i == BOARD_W - 1 ? '\n' : ' ';
    }

    brd_str[poss] = '\0';
    printf("%s\n", brd_str);
}

void FEN_board(int8_t *brd_int, char *fen_str)
{
    if (fen_str == NULL || brd_int == NULL)
    {
        return;
    }

    int poss = 0;

    for (int row_i = 0; row_i < BOARD_H; row_i++)
    {
        for (int col_i = 0; col_i < BOARD_W; col_i++)
        {
            int piece_i = (7 - row_i) * 8 + (col_i);
            enum Color piece_color = get_piece_color(brd_int[piece_i]);
            enum PieceType piece_type = get_piece_type(brd_int[piece_i]);

            fen_str[poss++] = get_FEN_character(piece_type, piece_color);
            if (col_i == BOARD_W-1 && row_i != BOARD_H - 1)
            {
                fen_str[poss++] = '/';
            }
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

    fen_str[poss] = '\0';
}

char get_FEN_character(enum PieceType piece_type, enum Color piece_color)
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

int get_directed_index_of_piece(int undirected_index, int direction)
{
    int row_i = undirected_index / 8;
    int col_i = undirected_index % 8;
    return direction == 1
               ? (7 - row_i) * 8 + (col_i)
               : (row_i) * 8 + (7 - col_i);
}

enum PieceType get_piece_type(int8_t piece)
{
    return abs(piece);
}

enum Color get_piece_color(int8_t piece)
{
    return (piece > 0) ? Color_WHITE : (piece < 0) ? Color_BLACK
                                                   : Color_NONE;
}