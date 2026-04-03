/*
Q. C Program to Remove all Characters in Second String which are present in First String
i/p
S1 = Bhima S2 = shankar
o/p
snkr
*/

#include <stdio.h>

int main()
{
    char s1[50];
    char s2[50];
    int remove[256] = {0};
    int i, k = 0;

    scanf("%49s", s1);
    scanf("%49s", s2);

    for (i = 0; s1[i] != '\0'; i++)
    {
        remove[(unsigned char)s1[i]] = 1;
    }

    for (i = 0; s2[i] != '\0'; i++)
    {
        if (!remove[(unsigned char)s2[i]])
        {
            s2[k++] = s2[i];
        }
    }
    s2[k] = '\0';

    printf("%s\n", s2);

    return 0;
}