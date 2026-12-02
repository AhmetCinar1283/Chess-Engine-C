/**
 * 5 & 3 = 0101 & 0011 = 0001 = 1
 * 5 | 3 = 0101 | 0011 = 0111 = 7
 * 5 ^ 3 = 0101 ^ 0011 = 0110 = 6
 * 1 << 4 = 00000001 << 4 = 00010000
 * 40 >> 3 = 00101000 >> 3 = 00000101
 * ~5 = ~00000101 = 11111010
 *
 * 0x0F = 00001111
 */

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define BIT_COUNT 8
#define SQUARE_COUNT 64

void check_bit_logic(void);
void print_bitboard(uint64_t bb);
void print_bit_squares(uint64_t x);
void print_bits8(uint8_t x);

uint64_t set_bit(uint64_t bb, int sq);
uint64_t clear_bit(uint64_t bb, int sq);

int test_bit(uint64_t bb, int sq); // 0 ya da 1
int8_t count_bits(uint64_t bb);    // kaç bit 1?

int main(void)
{
    // check_bit_logic();

    uint64_t bb = 0;

    bb = set_bit(bb, 28);
    bb = set_bit(bb, 27);
    bb = set_bit(bb, 0);
    bb = set_bit(bb, 6);
    bb = set_bit(bb, 61);

    printf("0x%016" PRIx64 "\n", bb);
    print_bit_squares(bb);

    int8_t bit_count = count_bits(bb);

    printf("bit count: %d\n", (int)bit_count);

    print_bitboard(bb);

    return 0;
}

void print_bitboard(uint64_t bb)
{
    int edge = SQUARE_COUNT / 8;
    for (int rank = 7; rank >= 0; rank--)
    {
        printf("%d ", rank+1);
        for (int file = 0; file < edge; file++)
        {
            int sq = rank * 8 + file;
            int bit = bb >> sq & 1;
            if (bit)
            {
                printf("x ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }

    printf("  ");
    for (int i = 0; i < edge; i++)
    {
        printf("%c ", 'a' + i);
    }
}

void check_bit_logic(void)
{
    uint8_t num = 13;
    print_bits8(num);

    print_bits8(5 & 3);
    print_bits8(5 | 3);
    print_bits8(5 ^ 3);
    print_bits8(1 << 4);
    print_bits8(40 >> 3);
    print_bits8(~5);
}

void print_bit_squares(uint64_t x)
{
    for (int8_t i = SQUARE_COUNT - 1; i >= 0; i--)
    {
        printf("%d", (int)((x >> i) & 1));
        if (i % 16 == 0)
        {
            printf("  ");
        }
        else if (i % 4 == 0)
        {
            printf(".");
        }
    }
    printf("\n");
}

void print_bits8(uint8_t x)
{
    for (int8_t i = BIT_COUNT - 1; i >= 0; i--)
    {
        printf("%d", (x >> i) & 1);
    }
    printf("\n");
}

uint64_t set_bit(uint64_t bb, int sq)
{
    uint64_t m = UINT64_C(1) << sq;
    bb |= m;
    return bb;
}
uint64_t clear_bit(uint64_t bb, int sq)
{
    uint64_t m = UINT64_C(1) << sq;
    bb &= ~m;
    return bb;
}

int8_t count_bits(uint64_t bb)
{
    int8_t total = 0;
    for (int i = 0; i < SQUARE_COUNT; i++)
    {
        int8_t bit = bb >> i & 1;
        total += bit;
    }
    return total;
}

int test_bit(uint64_t bb, int sq)
{
    return bb >> sq & 1;
}
