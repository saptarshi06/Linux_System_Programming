#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* using realloc and it's syntax  */

int main(){

    int *ptr = (int *)calloc(5, sizeof(int));
    int *temp = ptr;

    printf("Enter array elements \n");
    for(int i=0; i<5; i++){
        scanf("%d ", &ptr[i]);
    }
    printf("\n");
    printf("Base address of ptr %u", ptr);
    printf("\n");

    printf("Entered array elements \n");
    //accessing array elements using pointer to array
    for(int i=0; i<5; i++, ptr++){
        printf("%d ", *ptr);
    }
    printf("\n");

    ptr = temp; //get the base address again
    temp = (int *)realloc(ptr, 10 * sizeof(int)); //reallocate memory
    if(temp == NULL){
        printf("Unable to allocate memory !\n");
        exit(EXIT_FAILURE);
    }
    ptr = temp;
    for(int i=0; i<5; i++, ptr++);
    for(int i=0; i<5; i++, ptr++){
        scanf("%d ", &ptr);
    }
    printf("Entered array elements \n");
    //accessing array elements using pointer to array
    for(int i=0; i<10; i++, ptr++){
        printf("%d ", *ptr);
    }
    printf("\n");
    printf("Base address of temp after reallocation %u", ptr);
    //printf("\n");

    printf("\n");
    return 0;
}