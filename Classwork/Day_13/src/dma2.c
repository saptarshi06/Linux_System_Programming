#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* using Calloc and it's syntax  */

int main(){
    // int *ptr = (int *)malloc(5 * sizeof(int));
    // int *temp = ptr; // store base address
    // memset(ptr, 0, 5*sizeof(int));

    int *ptr = (int *)calloc(5, sizeof(int));
    int *temp = ptr;

    //printf("sizeof ptr : %ld", sizeof(ptr));

    // ptr[0] = 10;
    // ptr[1] = 20;
    // ptr[2] = 30;
    // ptr[3] = 40;
    // ptr[4] = 50;

    for(int i=0; i<5; i++){
        scanf("%d ", &ptr[i]);
    }
    
    //accessing array elements using array index
    for(int i=0; i<5; i++){
        printf("%d ",ptr[i]);
    }
    printf("\n");

    //accessing array elements using pointer to array
    for(int i=0; i<5; i++, ptr++){
        printf("%d ", *ptr);
    }
    printf("\n");
    ptr = temp; //get the base address again



    printf("\n");
    return 0;
}