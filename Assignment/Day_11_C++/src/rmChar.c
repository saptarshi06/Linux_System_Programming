/*
C Program to Remove all Characters in Second String which are present in First String
i/p
Bhima shankar is a C programme
o/p
Bhima snkr is a C programme
*/
#include <stdio.h>
#include <string.h>

int main() {
    char line[300];
    char first[50];
    char second[50];
    char rest[200];
    int remove[256] = {0}; //will be used to store ASCII values of characters
    int i, k = 0;

    fgets(line, sizeof(line), stdin);

    sscanf(line, "%s %s %[^\n]", first, second, rest);

    for (i = 0; first[i] != '\0'; i++) {
        remove[(unsigned char)first[i]] = 1;
    }

    for (i = 0; second[i] != '\0'; i++) {
        if (!remove[(unsigned char)second[i]]) {
            second[k++] = second[i];
        }
    }
    second[k] = '\0';

    printf("%s %s %s", first, second, rest);

    return 0;
}