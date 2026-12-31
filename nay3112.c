#include <stdio.h>

int main()
{
    if (fopen("input.inp", "r"))
    {
        freopen("input.inp", "r", stdin);
        freopen("output.out", "w", stdout);
    }

    int n;
    scanf("%d", &n);
    printf("so doc duoc la: %d", n);
    return 0;
}