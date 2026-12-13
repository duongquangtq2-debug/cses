#include <stdio.h>
#include <string.h>

char daytu[1005][2][30] = {0};

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    for (int i = 0; i < n; i++)
    {
        scanf("%s %s", daytu[i][0], daytu[i][1]);
    }

    for (int i = 1; i < n; i++)
    {
        if (strcmp(daytu[i][0], daytu[i - 1][1]) != 0)
        {
            printf("INVALID\n");
            return 0;
        }

        for (int j = 0; j < i; j++)
        {
            if (strcmp(daytu[i][0], daytu[j][0]) == 0 && strcmp(daytu[i][1], daytu[j][1]) == 0)
            {
                printf("REPEATED\n");
                return 0;
            }
        }
    }

    printf("VALID\n");
    return 0;
}