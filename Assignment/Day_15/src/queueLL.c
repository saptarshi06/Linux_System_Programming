#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node *next;
}NODE;

NODE *createNode(int);
void enqueue(int);
void dequeue();
void display();

NODE *front = NULL;
NODE *rear = NULL;

int main(){
    
    int choice, value;
    while (1) {
        printf("\n\n---Enter choice---");
        printf("\n1. Enqueue");
        printf("\n2. Dequeue");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter value to enqueue: ");
            scanf("%d", &value);
            enqueue(value);
            break;

        case 2:
            dequeue();
            break;

        case 3:
            display();
            break;

        case 4:
            printf("End !\n");
            exit(EXIT_SUCCESS);

        default:
            printf("Enter right choice");
        }
    }

    return 0;
}

NODE *createNode(int value){
    NODE *nn = (NODE *)malloc(sizeof(NODE));
    nn->data = value;
    nn->next = NULL;
    return nn;
}

void enqueue(int value){
    NODE *nn = createNode(value);
    if (rear == NULL){
        front = rear = nn;
        return;
    }
    rear->next = nn;
    rear = nn;
}

void dequeue(){
    if (front == NULL) {
        printf("Queue is empty");
        return;
    }
    NODE *temp = front;
    printf("Dequeued: %d", temp->data);
    front = front->next;
    free(temp);
    if (front == NULL)
        rear = NULL;
}

void display(){
    if (front == NULL){
        printf("Queue is empty");
        return;
    }
    NODE *temp = front;
    printf("Queue: ");
    while (temp != NULL){
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL");
}

