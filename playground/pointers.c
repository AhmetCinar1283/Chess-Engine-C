#include <stdio.h>
#include <assert.h>
#include <string.h>

void goto_index(char file, int rank, int *idx);

int main(void)
{
    for (int rank = 1; rank < 9; rank++)
    {
        for (int file = 1; file < 9; file++)
        {
            int index = -1;
            goto_index(file, rank, &index);
            printf("Index: %d\n", index);
        }
    }
}

void goto_index(char file, int rank, int *idx)
{
    *idx = (rank - 1) * 8 + (file - 1);
}