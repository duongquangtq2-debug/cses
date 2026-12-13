#include <stdio.h>

int dem = 0;
void stm(int x)
{
    int sum = 0;
    int temp = x;
    while (temp > 0)
    {
        int i = temp % 10;
        temp /= 10;
        sum = sum + i * i * i;
    }

    if (sum == x)
    {
        dem++;
        printf("%d ", x);
    }
}

int main()
{
    int a, b;
    scanf("%d %d", &a, &b);

    if (a < 0 || b < 0 || a > b)
    {
        printf("Invalid input");
        return 0;
    }

    for (int i = a; i <= b; i++)
    {
        stm(i);
    }

    if (dem == 0)
    {
        printf("No armstrong number");
    }
    return 0;
}