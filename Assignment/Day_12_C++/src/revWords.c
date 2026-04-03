#include <stdio.h>
#include <string.h>

void reverse(char str[], int start, int end);

int main()
{
    char str[100];
    int i = 0, start = 0;

    scanf("%[^\n]", str);

    while (1){
        if (str[i] == ' ' || str[i] == '\0'){
            reverse(str, start, i - 1);
            start = i + 1;
        }
        if (str[i] == '\0'){
            break;
        }
        i++;
    }


    printf("%s\n", str);

    return 0;
}

void reverse(char str[], int start, int end){
    char temp;
    while (start < end){
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}