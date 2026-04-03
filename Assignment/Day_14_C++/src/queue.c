#include <stdio.h>
#include <stdlib.h>

void enqueue(int val, int arr[], int size, int *front, int *rear);
void dequeue(int arr[], int *front, int *rear);
void display(int arr[], int front, int rear);

int main(){

    // int size;
    // scanf("%d",&size);
    int front = -1, rear = -1; //front will pop elements and rear will insert elements

    int size = 5;
    int arr[size];
    
    enqueue(2,arr,size,&front,&rear);
    enqueue(83,arr,size,&front,&rear);
    enqueue(27,arr,size,&front,&rear);
    enqueue(43,arr,size,&front,&rear);
    enqueue(10,arr,size,&front,&rear);
    enqueue(9,arr,size,&front,&rear);  // overflow condition

    printf("Entered queue elements are : \n");
    display(arr,front,rear);

    dequeue(arr, &front, &rear);
    printf("Queue elements after dequeue are : \n");
    display(arr,front,rear);

    return 0;

}

void enqueue(int val, int arr[], int size, int *front, int *rear){
    // int val;
    // printf("Enter element to add : ");
    // scanf("%d", &val);
    if(*rear == size-1){
        printf("Queue full\n");
        return;
    }
    else if(*front == -1 && *rear == -1){
        //queue is empty
        *front = 0;
        *rear = 0;
        arr[*rear] = val;
    }
    else{
        (*rear)++;
        arr[*rear] = val;
    }
}

void dequeue(int arr[], int *front, int *rear){
    if(*front == -1 && *rear == -1){
        printf("Queue empty\n");
    }
    else if(*front == *rear){
        //only one element is present in queue
        *front = -1;
        *rear = -1;
    }
    else{
        (*front)++;
    }
}

void display(int arr[], int front, int rear){
    if (front == -1) {
        printf("Queue is empty\n");
        return;
    }
    for(int i=front; i<=rear; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}