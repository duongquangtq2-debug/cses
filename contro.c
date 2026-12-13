#include <stdio.h>

int main()
{
    int n;
    scanf("%d", &n);
    if (n <= 0)
    {
        printf("Error");
        return 0;
    }

    int a[n];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    int p;
    scanf("%d", &p);

    for (int i = 0; i < n; i++)
    {
        if (i == p)
            continue;
        printf("%d ", a[i]);
    }

    return 0;
}