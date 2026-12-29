#include <stdio.h>

int main()
{
    if (fopen("input.inp", "r"))
    {
        freopen("input.inp", "r", stdin);
        freopen("output.out", "w", stdout);
    }

    return 0;
}