#include <stdio.h>

typedef struct
{
    int ngay;
    int thang;
    int nam;
} date;

typedef struct
{
    int li;
    int hoa;
    int sinh;
} diem;

typedef struct
{
    char mssv[20];
    char ten[20];
    date sinh;
    diem ketqua;
} sinhvien;

int main()
{
    sinhvien sv1 = {"202616593", "duong van quang", {16, 3, 2008}, {10, 10, 11}};
    printf("MSSV: %s\n", sv1.mssv);
    printf("Ten: %s\n", sv1.ten);
    printf("Ngay sinh: %02d/%02d/%d\n", sv1.sinh.ngay, sv1.sinh.thang, sv1.sinh.nam);
    printf("Diem -> Li: %d | Hoa: %d | Sinh: %d\n", sv1.ketqua.li, sv1.ketqua.hoa, sv1.ketqua.sinh);

    return 0;
}