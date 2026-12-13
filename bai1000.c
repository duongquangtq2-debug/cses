#include <stdio.h>

int main()
{
    int thang;

    printf("Nhap thang: ");
    scanf("%d", &thang);

    if (thang < 1 || thang > 12)
    {
        printf("Thang khong hop le! Vui long nhap thang tu 1 den 12.\n");
    }
    else
    {
        switch (thang)
        {
        case 4:
        case 6:
        case 9:
        case 11:
            printf("Thang %d co 30 ngay\n", thang);
            break;
        case 2:
            printf("Thang 2 co 28 hoac 29 ngay (tuy nam nhuan)\n");
            break;
        default:
            printf("Thang %d co 31 ngay\n", thang);
            break;
        }
    }

    return 0;
}