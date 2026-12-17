#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char danhsach[105][20];
int nhuan(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int check1(int y, int m, int d)
{
    if (y < 1 || m < 1 || m > 12 || d < 1)
        return 0;
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (nhuan(y))
        days[2] = 29;
    return d <= days[m];
}

int check(char x[])
{
    int y, m, d;
    sscanf(x, "%d-%d-%d", &y, &m, &d);
    return check1(y, m, d);
}

int cmp(const void *a, const void *b)
{
    char *x = (char *)a;
    char *y = (char *)b;
    return strcmp(x, y);
}
int main()
{
    int n, stt = 0;
    scanf("%d", &n);
    getchar();
    for (int i = 0; i < n; i++)
    {
        char ngaythang[20];
        fgets(ngaythang, sizeof(ngaythang), stdin);
        ngaythang[strcspn(ngaythang, "\n")] = '\0';
        if (check(ngaythang))
        {
            for (int j = 0; j < 20; j++)
            {
                danhsach[stt][j] = ngaythang[j];
            }
            stt++;
        }
    }
    if (stt < 2)
    {
        printf("NaN");
        return 0;
    }

    qsort(danhsach, stt, sizeof(danhsach[0]), cmp);

    printf("%s\n", danhsach[0]);
    printf("%s\n", danhsach[stt - 1]);
    return 0;
}