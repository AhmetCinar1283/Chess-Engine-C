#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n = 10;
    int *numbers = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        numbers[i] = i;
    }

    // // BUG 1
    // for (int i = 1; i <= n; i++)
    // {
    //     printf("i: %d, num: %d\n", i, numbers[i]);
    // }

    free(numbers);

    // // BUG 2
    // printf("%d", numbers[0]);

    // // BUG 3
    // free(numbers);

    // // BUG 4
    // int a[5];
    // a[5] = 1;

    // // BUG 5
    // int p;
    // {
    //     int y = 7;
    //     p = &y;
    // }
    // printf("%zu", *p);

    return 0;
}