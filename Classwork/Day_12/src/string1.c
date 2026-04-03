#include <stdio.h>

int main()
{
    char msg[] = "Hello, world";

    char *ptr = msg;
    int len = 0;

    while (*ptr != '\0')
    {
        putchar(*ptr);
        ptr++;
        len++;
    }

    printf("Length of the string = %d\n", len);
}