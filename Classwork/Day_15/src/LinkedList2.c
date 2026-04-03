#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node* next;
}NODE;

void displayList(NODE* );

int main(){
    NODE *nn=NULL, *head=NULL, *temp=NULL;
    int value=0, ch=1;

    while(ch){
        printf("Add value: ");
        scanf("%d", &value);

        //creating nodes
        nn = (NODE *)malloc(sizeof(NODE));
        if(nn == NULL){
            printf("Unable to add value");
            exit(EXIT_FAILURE);
        }

        //assigning value
        nn->val = value;
        nn->next = NULL;

        if(head == NULL){
            //no list is present
            head = nn; //base condition of the list
            temp = nn;
        }
        else{
            //list has atleast one node
            temp->next = nn;
            temp = temp->next; 
        }

        printf("Add node ? press 1\nTo continue/ exit press 0 ");
        scanf("%d",&ch);
    }

    printf("\nEntered linked list is:\n");
    displayList(head);

    printf("\n");
    return(EXIT_SUCCESS);
}

void displayList(NODE *temp){
    while(temp != NULL){
        printf("%d->",temp->val);
        temp = temp->next;
    }
    printf("NULL");
}

 
