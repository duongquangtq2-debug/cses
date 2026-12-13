#include <stdio.h>
#include <stdlib.h>

int main()
{
    char *arr = (char *)malloc(5 * sizeof(char));
    if (arr == NULL)
    {
        printf("loi cap phat bo nho");
        return 1;
    }
    char *temp = (char *)realloc(arr, 10 * sizeof(char));
    if (temp == NULL)
    {
        printf("loi cap phat bo nho");
        free(arr);
        return 1;
    }

    arr = temp;
    for (int i = 0; i < 10; i++)
    {
        arr[i] = 'c';
        printf("%c ", arr[i]);
    }

    free(arr);
    arr = NULL;
    return 0;
}