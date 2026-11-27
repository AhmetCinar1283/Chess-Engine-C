#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint64_t length = 8;
    uint64_t area = length * length;

    char w_pawn = 'P';
    char b_pawn = 'p';
    
    printf("The pawns are: %c and %c\n\n", w_pawn, b_pawn);
    printf("The area of a square with length %llu is %llu.\n", (unsigned long long)length, (unsigned long long)area);
    printf("The size of uint64_t is: %zu bytes\n", sizeof(uint64_t));
    
    uint8_t number = 255;
    printf("The number is: %u\n\n", number);
    number = number + 1;
    printf("After incrementing, the number is: %u\n", number);

    number = 0;
    printf("The number is: %u\n\n", number);
    number = number - 1;
    printf("After decrementing, the number is: %u\n", number);

    return 0;
}