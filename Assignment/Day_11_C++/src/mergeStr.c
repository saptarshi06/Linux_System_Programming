/*
Q5
alternativel merge two strings

i/p
Bhima
ABCDEOLM
o/p
BAhBiCmDaEOLM
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(){
    char str1[20];
    char str2[20];
    int length;
    char *new_str;
    int j = 0;

    // Read two input strings
    scanf("%s", str1);
    scanf("%s", str2);

    // Calculate total length of new string
    length = strlen(str1) + strlen(str2);

    // Allocate memory for new string (+1 for null terminator)
    new_str = (char *)malloc((length + 1) * sizeof(char));

    // Interleave characters from both strings
    for(int i = 0; i < strlen(new_str); i++){
        new_str[i] = str1[j];
        i += 1;
        new_str[i] = str2[j];
        j += 1;
    }

    // Print the resulting string
    puts(new_str);

    return 0;
}

/*
Output:
Saptarshi
Chattaraj
SCahpattatrasrhaij
*/