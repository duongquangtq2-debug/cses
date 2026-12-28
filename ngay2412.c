#include <stdio.h>
#include <string.h>

int main()
{
    char s[20];
    scanf("%s", s);

    char *p = s;
    char chuan[20];

    if (s[0] == '8' && s[1] == '4')
    {
        chuan[0] = '0';
        strcpy(chuan + 1, s + 2);
        p = chuan;
    }

    if (strncmp(p, "096", 3) == 0 || strncmp(p, "097", 3) == 0 || strncmp(p, "098", 3) == 0 ||
        strncmp(p, "086", 3) == 0 || strncmp(p, "032", 3) == 0 || strncmp(p, "033", 3) == 0 ||
        strncmp(p, "034", 3) == 0 || strncmp(p, "035", 3) == 0 || strncmp(p, "036", 3) == 0 ||
        strncmp(p, "037", 3) == 0 || strncmp(p, "038", 3) == 0 || strncmp(p, "039", 3) == 0)
    {
        printf("Viettel");
    }
    else if (strncmp(p, "088", 3) == 0 || strncmp(p, "091", 3) == 0 || strncmp(p, "094", 3) == 0 ||
             strncmp(p, "081", 3) == 0 || strncmp(p, "082", 3) == 0 || strncmp(p, "083", 3) == 0 ||
             strncmp(p, "084", 3) == 0 || strncmp(p, "085", 3) == 0)
    {
        printf("Vinaphone");
    }
    else if (strncmp(p, "090", 3) == 0 || strncmp(p, "093", 3) == 0 || strncmp(p, "089", 3) == 0 ||
             strncmp(p, "070", 3) == 0 || strncmp(p, "076", 3) == 0 || strncmp(p, "077", 3) == 0 ||
             strncmp(p, "078", 3) == 0 || strncmp(p, "079", 3) == 0)
    {
        printf("Mobiphone");
    }
    else if (strncmp(p, "092", 3) == 0 || strncmp(p, "056", 3) == 0 || strncmp(p, "058", 3) == 0)
    {
        printf("Vietnamobile");
    }
    else if (strncmp(p, "099", 3) == 0 || strncmp(p, "0199", 4) == 0)
    {
        printf("ITelecom");
    }
    else if (strncmp(p, "055", 3) == 0)
    {
        printf("Wintel");
    }

    return 0;
}