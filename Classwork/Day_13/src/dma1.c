#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* using Malloc and it's syntax  */

int main(){
    int *ptr = (int *)malloc(5 * sizeof(int));
    int *temp = ptr; // store base address

    //printf("sizeof ptr : %ld", sizeof(ptr));

    ptr[0] = 10;
    ptr[1] = 20;
    ptr[2] = 30;
    ptr[3] = 40;
    ptr[4] = 50;
    
    for(int i=0; i<5; i++){
        printf("%d ",ptr[i]);
    }
    printf("\n");

    for(int i=0; i<5; i++, ptr++){
        printf("%d ", *ptr);
    }
    printf("\n");
    ptr = temp; //get the base address again



    printf("\n");
    return 0;
}