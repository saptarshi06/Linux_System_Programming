#include <stdio.h>
#include <string.h>

int main(){
    char str1[]="Hello", str2[]="World";
    int len = strlen(str1)+ strlen(str2);

    int idx = 0;
    char final[len+1];

    for(int i=0; i<len; i++){
        final[i] = str1[idx];
        i++;
        final[i] = str2[idx];
        idx++;
    }
    final[len] = '\0';

    printf("%s\n", final);
    return 0;

}