#include <stdio.h>
#include <string.h>
#include <ctype.h>

char str[260];
char ans[260];
int main()
{
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';
    ans[0] = '\0';
    int stt = 1;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (isalpha(str[i]) || isdigit(str[i]) || str[i] == ' ')
        {
            if (str[i] == ans[stt - 1])
                continue;

            ans[stt++] = str[i];
        }
    }
    for (int i = 1; i < stt; i++)
    {
        printf("%c", ans[i]);
    }
    return 0;
}