#include <stdio.h>
#include <stdlib.h>
#define max_n 200003

int n;
char ar[max_n];
int coso = 31;
int M = 1e9 + 7;
long long H[max_n], P[max_n];
long long mangchuoi[max_n];

void tienxuli()
{
    P[0] = 1;
    H[0] = 0;

    for (int i = 1; i <= n; i++)
    {
        P[i] = (P[i - 1] * coso) % M;
        H[i] = (H[i - 1] * coso + (ar[i] - 'a' + 1)) % M;
    }

    return;
}

long long day(int i, int j)
{
    long long ans = (H[j] - H[i - 1] * P[j - i + 1]) % M;
    if (ans < 0)
        ans += M;
    return ans;
}

int cpAsc(const void *a, const void *b)
{
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;
    return (x > y) - (x < y);
}

int daydai(int k)
{
    for (int i = 1; i <= n - k + 1; i++)
    {
        mangchuoi[i - 1] = day(i, i + k - 1);
    }
    qsort(mangchuoi, n - k + 1, sizeof(long long), cpAsc);

    for (int i = 0; i < n - k; i++)
    {
        if (mangchuoi[i] == mangchuoi[i + 1])
            return 1;
    }
    return 0;
}

int main()
{

    scanf("%d\n", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%c", &ar[i]);
    }
    tienxuli();

    int ans = 0;
    for (int k = 1 << 18; k > 0; k /= 2)
    {
        if (daydai(ans + k))
            ans += k;
    }

    printf("%d", ans);

    return 0;
}