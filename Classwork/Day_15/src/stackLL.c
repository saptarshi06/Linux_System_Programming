#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node *next;
}NODE;

NODE *top = NULL;

void push(int val){
    NODE *nn = (NODE *)malloc(sizeof(NODE));
    nn->data = val;
    nn->next = top;
    top = nn;
}

void pop(){
    if(top == NULL){
        printf("Stack is empty\n");
        return;
    }
    NODE *temp = top;
    printf("Popped out element: %d", temp->data);
    free(temp);
}

void displayStack(){
    NODE *temp = top;
    if(temp == NULL){
        printf("Stack empty\n");
        return;
    }
    printf("Stack elements are -\n");
    while(temp != 0){
        printf("%d ", temp->data);
        temp = temp->next;
    }
}

int main(){
    int ch, val;
   do{
        printf("\nPress,\n1. Push\n2. Pop\n3. Display\n0. Exit");
        printf("\nChoice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("\nEnter value of element: ");
                scanf("%d",&val);
                push(val);
                break;
            case 2:
                pop();
                break;
            case 3:
                displayStack();
                break;
            case 0:
                printf("\nEnd\n");
                break;
            default:
                printf("\nEnter the correct choice\n");
        }
        
    }while(ch !=0);

    return 0;
}

