#include <stdio.h>
#include <stdlib.h>

void push(int val, int arr[], int size, int *top); //will add elemnts from current top position
void pop(int arr[], int *top);            //will pop from top element
void display(int arr[], int top);

int main(){
    // int size;
    // printf("Enter array size: ");
    // scanf("%d", &size);
    
    int size = 5;
    int arr[size];
    int top = -1;

    //enter array elements
    // for(int i=0; i<size; i++){
    //     push(arr, size, &top);
    // }

    push(12, arr, size, &top);
    push(34, arr, size, &top);
    push(20, arr, size, &top);
    push(9, arr, size, &top);
    push(56, arr, size, &top);
    push(87, arr, size, &top); //this push will overflow, when array size is fixed to 5
    push(19, arr, size, &top); //this push will overflow, when array size is fixed to 5

    //print array elements
    printf("Entered array elements are : \n");
    display(arr, top);

    pop(arr, &top);

    //print array elements
    printf("Array elements after pop operation : \n");
    display(arr, top);

    return 0;
    
}

void push(int val, int arr[], int size, int *top){
    // int val;
    // printf("Enter value : ");
    // scanf("%d", &val);
    if(*top == size-1){
        printf("Stack is full\n");
        return;
    }
    (*top)++;
    arr[*top] = val;
}

void pop(int arr[], int *top) {
    if (*top == -1) {
        printf("Stack is empty\n");
        return;
    }
    (*top)--;
}

void display(int arr[], int top){
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    for(int i=0; i<=top; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}