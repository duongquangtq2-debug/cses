#include <stdio.h>
#include <stdlib.h>
int cmp(const void *a, const void *b)
{
    int x = *(int *)a;
    int y = *(int *)b;
    return (x < y) - (x > y);
}
typedef struct
{
    char ten[35];
    int thang;
    int hoa;
    int thua;
    int banthang;
    int banthua;
    int diem;
} chiso;

chiso doi[25];
int diem[25];
int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        scanf("%s", doi[i].ten);
    }
    for (int i = 0; i < n * (n - 1) / 2; i++)
    {
        int a, b, x, y;
        scanf("%d %d %d %d", &a, &b, &x, &y);
        a--;
        b--;
        if (x > y)
        {
            doi[a].thang++;
            doi[b].thua++;
        }
        else if (x < y)
        {
            doi[b].thang++;
            doi[a].thua++;
        }
        else
        {
            doi[a].hoa++;
            doi[b].hoa++;
        }
    }

    for (int i = 0; i < n; i++)
    {
        int x = doi[i].thang * 3 + doi[i].hoa;
        doi[i].diem = x;
        diem[i] = x;
    }

    qsort(diem, n, sizeof(diem[0]), cmp);
    for (int stt = 0; stt < 3; stt++)
    {
        for (int i = 0; i < n; i++)
        {
            if (doi[i].diem == diem[stt])
            {
                printf("%s %d\n", doi[i].ten, doi[i].diem);
            }
        }
    }

    return 0;
}