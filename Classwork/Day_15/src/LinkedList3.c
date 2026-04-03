#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node* next;
}NODE;

void displayList(NODE* );
NODE *createNode();
NODE *addBegin(NODE *, int);
NODE *addEnd(NODE *, int);
NODE *addAfter(NODE *, int, int);
NODE *deleteNode(NODE *, int);
void freeNodes(NODE *);

int main(){
    NODE *nn=NULL, *head=NULL, *temp=NULL;
    int value=0, ch=1, after=1;

    while(ch){

        printf("\nPress");
        printf("\n1. Add node in the begining");
        printf("\n2. Add node in the end");
        printf("\n3. Add node after a value");
        printf("\n4. Delete Node");
        printf("\n5. Display");
        printf("\n6. Exit");
        printf("\nChoice: ");

        scanf("%d",&ch);

        switch(ch){
            case 1:
                printf("\nEnter the value of the Node: ");
                scanf("%d",&value);
                head = addBegin(head,value);
                break;
            case 2:
                printf("\nEnter the value of the Node: ");
                scanf("%d",&value);
                head = addEnd(head,value);
                break;
            case 3:
                printf("\nEnter the value of the Node to be searched: ");
                scanf("%d",&after);
                printf("\nEnter the value of the Node to be inserted: ");
                scanf("%d",&value);
                head = addAfter(head,after, value);
                break;
            case 4:
                printf("\nEnter the value of the Node to be deleted: ");
                scanf("%d",&value);
                head = deleteNode(head, value);
                break;
            case 5:
                displayList(head);
                break;
            case 6:
                freeNodes(head);
                exit(EXIT_SUCCESS);
            default:
                printf("\nEnter the correct choice");
        }
    }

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

NODE *createNode(){
    return (NODE *)malloc(sizeof(NODE));
}

NODE *addEnd(NODE *head, int val){
    NODE *nn = createNode();
    nn->val = val;
    nn->next = NULL;

    if(head == NULL){
        head = nn;
        return head;
    }
    else{
        NODE *temp = head;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = nn;
    }
    return head;
}

NODE *addBegin(NODE *head, int val)
{
    NODE *nn = createNode();
    nn->val = val;
    nn->next = head;
    return nn;
}

NODE *addAfter(NODE *head, int after, int val)
{
    NODE *temp = head;
    while(temp != NULL && temp->val != after)
        temp = temp->next;
    
    if(temp == NULL)
    {
        printf("\nvalue %d not found in the list",after);
        return head;
    }
    NODE *nn = createNode();
    nn->val = val;
    nn->next = NULL;
    nn->next = temp->next;
    temp->next = nn;
    return head;

}

NODE *deleteNode(NODE *head, int val){
    NODE *temp = head;
    NODE *prev = NULL;

    if(head == NULL){
        printf("\nList is empty");
        return head;
    }
    if(head->val == val){
        head = head->next;
        free(temp);
        return head;
    }

    while(temp != NULL && temp->val != val){
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL){
        printf("\n%d Value not found in the list", val);
        return head;
    }

    prev->next = temp->next;
    free(temp);

    return head;
}

void freeNodes(NODE *head){
    NODE *temp;
    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
    printf("\nAll nodes are freed\n");
}