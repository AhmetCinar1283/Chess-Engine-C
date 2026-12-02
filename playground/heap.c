#include <stdlib.h>


int *make_sequence(int n);


int main(void)
{
    int *numbers1 = make_sequence(3);
    int *numbers2 = make_sequence(4);
    int *numbers3 = make_sequence(5);

    

    free(numbers1);
    free(numbers2);
    free(numbers3);

}

/**
 * Returns a heap array. The caller must free() it.
 * 
 * @brief malloc array, [1....n]
 * 
 * @param n number of numbers
 * @return array created malloc have intagers
 */
int *make_sequence(int n)
{
    if (n <= 0){
        return NULL;
    }

    int *numbers = malloc(n * sizeof(int));

    if (numbers == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++)
    {
        numbers[i] = i+1;
    }
    return numbers;
}

