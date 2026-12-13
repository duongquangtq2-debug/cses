#include <stdio.h>
#include <stdbool.h>

int main()
{
    int board[100];

    int i = 0;
    do
    {
        scanf("%d", &board[i]);
    } while (board[i++] > 0);

    double sum = 0;
    int solg = 0;
    int max_board = -1;
    bool chiahet = 0;
    for (int j = 0; j < i - 1; j++)
    {
        if (board[j] % 7 == 0)
        {
            sum += board[j];
            solg++;
        }

        if (board[j] > max_board)
            max_board = board[j];
    }

    printf("%lf\n", sum / solg);
    printf("%d\n", max_board);
    
    for (int j = 0; j < i - 1; j++)
    {
        if (board[j] % 5 == 0)
        {
            chiahet = true;
            printf("%d ", board[j]);
        }
    }

    if (!chiahet)
        printf("khong");

    return 0;
}