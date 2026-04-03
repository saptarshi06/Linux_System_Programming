#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* character dynamic array */
int main(){

    char *name = NULL;
    int len = 0;
    name = (char *)calloc(50, sizeof(char));

    if(name==NULL){
        printf("Unable to allocate memory\n");
        exit(EXIT_FAILURE);
    }

    scanf("%s", name);
    printf("Hi %s !!", name);

    free(name);


    printf("\n");
    return 0;
}