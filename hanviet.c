#include <stdio.h>
#include <string.h>
#include <ctype.h>

char hanviet[11][5] = {
    "",     // 0
    "nhat", // 1
    "nhi",  // 2
    "tam",  // 3
    "tu",   // 4
    "ngu",  // 5
    "luc",  // 6
    "that", // 7
    "bat",  // 8
    "cuu",  // 9
    "thap"  // 10
};

int main()
{
    int n;
    scanf("%d", &n);
    if (n < 1 || n > 99)
    {
        printf("-1");
        return 0;
    }
    int a = n / 10, b = n % 10;
    if (a == 1)
        printf("thap ");
    else if (a != 0)
        printf("%s thap ", hanviet[a]);

    if (b != 0)
        printf("%s", hanviet[b]);

    return 0;
}