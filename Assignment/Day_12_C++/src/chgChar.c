#include <stdio.h>


void invert_char(char str[]);

int main()
{
    char str[100];

    printf("Enter a string:\n");
    scanf("%99[^\n]", str);

    invert_char(str);
    printf("%s\n", str);

    return 0;
}

void invert_char(char str[])
{
    int i = 0;
    while (str[i] != '\0'){
        if (str[i] >= 'a' && str[i] <= 'z'){
            str[i] = str[i] - 32;
        }
        else if (str[i] >= 'A' && str[i] <= 'Z'){
            str[i] = str[i] + 32;
        }
        i++;
    }
}