#include <stdio.h>
#include <stdlib.h>


void bubble_sort(int *arr, int size);
int main(){
    int size;

    scanf("%d", &size);

    int arr[size];
    for(int i=0; i<size; i++){
        scanf("%d", &arr[i]);
    }

    bubble_sort(arr, size);
    for(int i=0; i<size; i++){
        printf("%d ", arr[i]);
    }

    printf("\n");
    return 0;
}

void bubble_sort(int *arr, int size){
    int *ptr = arr;
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(*(ptr+j) > *(ptr+j+1)){
                int temp = *(ptr+j);
                *(ptr+j) = *(ptr+j+1);
                *(ptr+j+1) = temp;
            }
        }
    }
    free(ptr);
}
