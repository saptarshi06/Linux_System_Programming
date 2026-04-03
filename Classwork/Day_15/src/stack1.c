#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int stack[MAX];
int top=-1;
int bottom = -1;

void pop();
void push();
void display();

int main(){
    int ch=0;
    top = bottom;
    while(1){
        printf("Press \n1. Push\n2. Pop\n3. Display\n4 Exit\n");
        scanf("%d", &ch);
        switch(ch){
            case 1:
                push();
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Code exited, thank you !");
                exit(EXIT_FAILURE);
            default:
                printf("Enter the correct choice: ");
                //system("clear");
                break;

        }
    }
}

void push(){
    if(top == MAX-1){
        // Overflow condition
        printf("Stack is full\n");
        return;
    }
    printf("Enter the value to be pushed : ");
    scanf("%d", &stack[++top]);
}

void pop(){
    if(top == bottom){
        printf("Stack is empty\n");
        return;
    }
    printf("Popped out element : %d\n", stack[top--]);
}

void display(){
    if(top == bottom){
        printf("Stack is empty");
        return;
    }
    // for(int i=0; i<=top; i++){
    //     printf("%d ", stack[i]);
    // }
    printf("\n======List is============\n");
    for(int it=top;it>=0;it--){
        printf("%d ",stack[it]);
    }
    printf("\n");
}
