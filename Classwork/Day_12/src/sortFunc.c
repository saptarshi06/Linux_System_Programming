#include <stdio.h>

void getElements(int *arr,int len);
void displayElements(int *arr, int len);
void sortAsc(int *arr, int len);
void sortDesc(int *arr, int len);

int main(){
    int len;

    scanf("%d", &len);
    int arr[len];

    getElements(arr, len);
    printf("Entered elements --\n");
    displayElements(arr, len);
    sortAsc(arr, len);
    printf("Ascending order sorting --\n");
    displayElements(arr, len);
    sortDesc(arr, len);
    printf("Descending order sorting --\n");
    displayElements(arr, len);

    return 0;
}

void getElements(int *arr, int len){
    for(int i=0; i<len; i++){
        scanf("%d", &arr[i]);
    }
    printf("\n");
}

void displayElements(int *arr, int len){
    for(int i=0; i<len; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void sortAsc(int *arr, int size){
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(arr[j] > arr[j+1]){
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void sortDesc(int *arr, int size){
    for(int i=0; i<size-1; i++){
        for(int j=0; j<size-i-1; j++){
            if(arr[j] < arr[j+1]){
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}