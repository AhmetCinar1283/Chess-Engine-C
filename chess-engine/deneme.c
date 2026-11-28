#include <stdio.h>

void change_array(int values[])
{
    values[0] = 99;
}

void change_number(int number)
{
    number = 99;
}

int main(void)
{
    int values[3] = {1, 2, 3};
    int x = 1;

    change_array(values);
    change_number(x);

    printf("values[0] = %d\n", values[0]);   /* 99 */
    printf("x = %d\n", x);                   /* 1: değişmedi */
    return 0;
}