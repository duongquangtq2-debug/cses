#include <stdio.h>
#include <math.h>
int dem = 0;

void scp(int x)
{
    int n = sqrt(x);
    if (n * n == x)
    {
        int tf = 1;
        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
                tf = 0;
        }
        if (tf)
            dem++;
    }
}

int main()
{
    int a, b;
    scanf("%d %d", &a, &b);

    for (int i = a; i <= b; i++)
    {
        scp(i);
    }
    printf("%d", dem);
    return 0;
}