#include <stdio.h>

#define SQUARE(x) ((x) * (x))

int main(void) {
    int length = 8;
    int area = SQUARE(length);
    printf("The area of a square with length %d is %d.\n", length, area);
    return 0;
}