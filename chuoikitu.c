#include <stdio.h>
#include <string.h>
#include <ctype.h>

char ten[100][50];

int main()
{
    int n;
    scanf("%d\n", &n);

    for (int i = 0; i < n; i++)
    {
        fflush(stdin);
        fgets(ten[i], sizeof(ten[i]), stdin);
        ten[i][strcspn(ten[i], "\n")] = '\0';
    }

    for (int i = 0; i < n; i++)
    {
        int tf = 1;
        for (int j = 0; ten[i][j] != '\0'; j++)
        {
            if (ten[i][j] == ' ')
            {
                printf(" ");
                tf = 1;
                continue;
            }
            if (tf)
            {
                printf("%c", toupper(ten[i][j]));
                tf = 0;
            }
            else
            {
                printf("%c", tolower(ten[i][j]));
            }
        }
        printf("\n");
    }
    return 0;
}