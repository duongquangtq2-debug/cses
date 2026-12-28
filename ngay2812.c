#include <stdio.h>
#include <stdlib.h>
#define maxn 100005
typedef struct
{

} sinhvien;

int main()
{
    int *x = (int *)malloc(maxn * sizeof(int));
    if (x == NULL)
        return 0;
    free(x);
    return 0;
}