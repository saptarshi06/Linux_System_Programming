#include <stdio.h>

typedef struct Node{
    int val;
    int *ptr;
    //struct Node *next;
}NODE;

int main(){
    NODE n1,n2,n3;
    NODE *tptr;

    n1.val = 10;
    n1.ptr = NULL;

    n2.val = 20;
    n2.ptr = NULL;

    n3.val = 30;
    n3.ptr = NULL;

    n1.ptr = &n2;
    n2.ptr = &n3;

    printf("Address of n1: %d\n", &n1);
    printf("Address of n2: %d\n", &n2);
    printf("Address of n3: %d\n", &n3);

    printf("Address of n1.ptr: %d\n", n1.ptr);
    printf("Address of n2.ptr: %d\n", n2.ptr);
    printf("Address of n3.ptr: %d\n", n3.ptr);


    //traversing in LL
    // tptr = &n1;
    // printf("n2.val = %d\n", tptr->val);
    // tptr = tptr->ptr;
    // printf("n3.val = %d\n", tptr->val);
    // tptr = tptr->ptr;
    // printf("n4.val = %d\n", tptr->val); //segmentation fault

    //inserting node in between
    NODE n4;
    n4.val = 40;
    n4.ptr = NULL;

    n4.ptr = n1.ptr;
    n1.ptr = &n4;

    //inserting node at end
    NODE n5;
    n5.val = 50;
    n5.ptr = NULL;

    n3.ptr = &n5;
    n5.ptr = NULL;

    //Printing list
    printf("\nList is \n");
    tptr = &n1;
    while(tptr != NULL)
    {
        printf("%d->", tptr->val);
        tptr = tptr->ptr;
        
    }
    printf("NULL\n");

    


    return 0;
}



