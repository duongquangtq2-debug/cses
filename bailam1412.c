#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char studentID[11];
    char problemID[51];
    char submitDate[11];
    char submitTime[10];
    int result;
} LOG;

int readExamQuestions(char lstExamQuestions[][50])
{
    int so_bai = 0;
    while (scanf("%s", lstExamQuestions[so_bai]) == 1)
    {
        if (strcmp(lstExamQuestions[so_bai], "-1") == 0)
        {
            break;
        }
        so_bai++;
    }
    return so_bai;
}

int readLog(LOG *logArr)
{
    int stt = 0;
    while (scanf("%s", logArr[stt].studentID) == 1)
    {
        if (strcmp(logArr[stt].studentID, "-1") == 0)
        {
            break;
        }
        scanf("%s %s %s %d",
              logArr[stt].problemID,
              logArr[stt].submitDate,
              logArr[stt].submitTime,
              &logArr[stt].result);
        stt++;
    }
    return stt;
}

int numberofSubmits(LOG *logArr, int size)
{
    int so_sv = 0;
    for (int i = 0; i < size; i++)
    {
        int da_dem = 0;
        for (int j = 0; j < i; j++)
        {
            if (strcmp(logArr[i].studentID, logArr[j].studentID) == 0)
            {
                da_dem = 1;
                break;
            }
        }
        if (da_dem == 0)
        {
            so_sv++;
        }
    }
    return so_sv;
}

int getResultofStudentId(char lstExamQuestions[][50], int numQuestions, LOG *logArr, int size, const char *studentID)
{
    int tong_diem = 0;
    for (int q = 0; q < numQuestions; q++)
    {
        int diem_cao_nhat = 0;
        for (int i = 0; i < size; i++)
        {
            if (strcmp(logArr[i].studentID, studentID) == 0 &&
                strcmp(logArr[i].problemID, lstExamQuestions[q]) == 0)
            {
                if (logArr[i].result > diem_cao_nhat)
                {
                    diem_cao_nhat = logArr[i].result;
                }
            }
        }
        tong_diem += diem_cao_nhat;
    }
    return tong_diem;
}

void printStudentExamDetail(char lstExamQuestions[][50], int numQuestions, LOG *logArr, int size, const char *studentID)
{
    int da_xu_ly[15] = {0};

    for (int i = 0; i < size; i++)
    {
        if (strcmp(logArr[i].studentID, studentID) != 0)
        {
            continue;
        }

        int chi_so_bai = -1;
        for (int q = 0; q < numQuestions; q++)
        {
            if (strcmp(logArr[i].problemID, lstExamQuestions[q]) == 0)
            {
                chi_so_bai = q;
                break;
            }
        }

        if (chi_so_bai == -1 || da_xu_ly[chi_so_bai] == 1)
        {
            continue;
        }

        da_xu_ly[chi_so_bai] = 1;
        int vi_tri_tot_nhat = i;

        for (int j = i + 1; j < size; j++)
        {
            if (strcmp(logArr[j].studentID, studentID) == 0 &&
                strcmp(logArr[j].problemID, lstExamQuestions[chi_so_bai]) == 0)
            {
                if (logArr[j].result > logArr[vi_tri_tot_nhat].result)
                {
                    vi_tri_tot_nhat = j;
                }
            }
        }

        printf("%s %s %s %d\n",
               logArr[vi_tri_tot_nhat].problemID,
               logArr[vi_tri_tot_nhat].submitDate,
               logArr[vi_tri_tot_nhat].submitTime,
               logArr[vi_tri_tot_nhat].result);
    }
}

void printSubmitStatistic(char lstExamQuestions[][50], int numQuestions, LOG *logArr, int size)
{
    for (int q = 0; q < numQuestions; q++)
    {
        int so_lan = 0;
        int tong_diem = 0;

        for (int i = 0; i < size; i++)
        {
            if (strcmp(logArr[i].problemID, lstExamQuestions[q]) == 0)
            {
                so_lan++;
                tong_diem += logArr[i].result;
            }
        }

        double trung_binh = (so_lan > 0) ? ((double)tong_diem / so_lan) : 0.0;
        printf("%s %d %.2f\n", lstExamQuestions[q], so_lan, trung_binh);
    }
}

int main()
{
    char lstExamQuestions[15][50];
    int numQuestions = readExamQuestions(lstExamQuestions);

    LOG *logArr = (LOG *)malloc(1005 * sizeof(LOG));
    if (logArr == NULL)
    {
        return 0;
    }

    int size = readLog(logArr);

    char studentID[11];
    if (scanf("%s", studentID) != 1)
    {
        strcpy(studentID, "");
    }

    printf("%d\n", numberofSubmits(logArr, size));
    printf("%d\n", getResultofStudentId(lstExamQuestions, numQuestions, logArr, size, studentID));
    printStudentExamDetail(lstExamQuestions, numQuestions, logArr, size, studentID);
    printSubmitStatistic(lstExamQuestions, numQuestions, logArr, size);

    free(logArr);
    return 0;
}