#include <stdio.h>
#include <stdlib.h>
int main(){
    int arr[] = {12, 34, 2, 50, 9, 28};
    int size = sizeof(arr)/sizeof(arr[0]);
    for(int i=0; i<size; i++){
        int min_idx = i;
        for(int j=i+1; j<size; j++){
            if(arr[min_idx] > arr[j]){
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }

    for(int i=0; i<size; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}