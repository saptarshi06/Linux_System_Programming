#include <stdio.h>

void displayList(int []);

int main(){
    int a[] ={1,2,3,4,5,4};
    displayList(a);
}

void displayList(int arr[]){
    int len = sizeof(arr)/sizeof(arr[0]);
    for(int i=0; i<len; i++){
        printf("%d", arr[i]);
    }
    printf("\n");
}