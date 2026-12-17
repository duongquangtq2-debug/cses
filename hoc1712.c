#include <stdio.h>
#include <string.h>

typedef struct
{
    char baihat[50];
    char nhacsi[50];
    char casi[50];
} thongtin;

thongtin danhsach[1005];
int soluot[1005];
int main()
{
    int n;
    scanf("%d", &n);
    getchar();
    for (int i = 0; i < n; i++)
    {
        fgets(danhsach[i].baihat, sizeof(danhsach[i].baihat), stdin);
        danhsach[i].baihat[strcspn(danhsach[i].baihat, "\n")] = '\0';

        fgets(danhsach[i].nhacsi, sizeof(danhsach[i].nhacsi), stdin);
        danhsach[i].nhacsi[strcspn(danhsach[i].nhacsi, "\n")] = '\0';

        fgets(danhsach[i].casi, sizeof(danhsach[i].casi), stdin);
        danhsach[i].casi[strcspn(danhsach[i].casi, "\n")] = '\0';
    }

    while (1)
    {
        char chon[50];
        fgets(chon, sizeof(chon), stdin);
        chon[strcspn(chon, "\n")] = '\0';
        if (strcmp(chon, "-1") == 0)
            break;
        for (int i = 0; i < n; i++)
        {
            if (strcmp(chon, danhsach[i].baihat) == 0)
            {
                soluot[i]++;
            }
        }
    }
    int maxl = 0;
    for (int i = 0; i < n; i++)
    {
        if (soluot[i] > maxl)
            maxl = soluot[i];
    }

    if (maxl == 0)
    {
        printf("NaN");
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (soluot[i] == maxl)
                printf("%s\n", danhsach[i].casi);
        }
    }
    return 0;
}