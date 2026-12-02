#include <stdio.h>
#include <stdlib.h>


/**
 * @brief malloc array, [1....n]
 * 
 * Returns a heap array. The caller must free() it.
 * 
 * @param n number of numbers
 * @return array created malloc have intagers
 */
int *make_sequence(int n);

/**
 * @brief print int arrays
 * 
 * @param arr array
 * @param n length of array
 */
void print_array(const int *arr, int n);

int main(void)
{

    int n1 = 3;
    int n2 = 4;
    int n3 = 5;

    int *numbers1 = make_sequence(n1);
    int *numbers2 = make_sequence(n2);
    int *numbers3 = make_sequence(n3);

    print_array(numbers1, n1);
    print_array(numbers2, n2);
    print_array(numbers3, n3);

    free(numbers1);
    free(numbers2);
    free(numbers3);

}

void print_array(const int *arr, int n)
{
    if (arr)
    {

        printf("[");
        for (int i = 0; i < n; i++)
        {
            if (i+1 == n)
            {
                printf("%d", arr[i]);
            }
            else
            {
                printf("%d, ", arr[i]);
            }
            
        }
        printf("]\n");
    }
}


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

