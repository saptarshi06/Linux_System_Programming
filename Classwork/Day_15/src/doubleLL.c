#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node* prev;
    struct node* next;
}NODE;

NODE *createNode(int);
NODE *insertEnd(NODE *, int);
void display(NODE *);

int main(){
    NODE *head = NULL;
    int n, value, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &value);
        head = insertEnd(head, value);
    }
    display(head);

    return 0;
}

NODE *createNode(int value)
{
    NODE *nn = (NODE *)malloc(sizeof(NODE));
    nn->data = value;
    nn->prev = NULL;
    nn->next = NULL;
    return nn;
}

NODE *insertEnd(NODE *head, int value)
{
    NODE *nn = createNode(value);

    if (head == NULL)
        return nn;

    NODE *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = nn;
    nn->prev = temp;

    return head;
}

void display(NODE *head)
{
    printf("\nEntered doubly linked List:\n");
    while (head != NULL) {
        printf("%d <-> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

