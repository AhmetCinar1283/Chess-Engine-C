#include <stdio.h>

static int square_of(int n)
{
    int result = n * n;
    return result;
}

static int sum_of_squares(int a, int b)
{
    int first = square_of(a);
    int second = square_of(b);
    return first + second;
}

static int *make_number(void)
{
    int number = 42;
    return &number;
}

int main(void)
{
    int *p = make_number();
    printf("address: %p\n", (void *)p);
    printf("value: %d\n", *p);

    int total = sum_of_squares(3, 4);
    printf("%d\n", total);
    return 0;
}
