#include <stdio.h>
#include <string.h>
#include <ctype.h>
char arr[105];
int dapan[1000] = {0};

int main()
{
    fgets(arr, sizeof(arr), stdin);
    arr[strcspn(arr, "\n")] = '\0';

    for (int i = 0; arr[i] != '\0'; i++)
    {
        char x = tolower(arr[i]);
        if (isalpha(x))
        {
            dapan[x - 'a']++;
        }
    }
    for (char i = 'a'; i <= 'z'; i++)
    {
        if (dapan[i - 'a'] > 0)
        {
            printf("%c: %d\n", i, dapan[i - 'a']);
        }
    }

        return 0;
}