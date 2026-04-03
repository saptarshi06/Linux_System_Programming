#include <stdio.h>
#include <string.h>

struct book{
        char title[50];
        float price;
    }b1,b2;

int main(){
    
    struct book b3, b4;

    printf("Size of book = %ld\n", sizeof(b4));

    strcpy(b1.title, "C programming");
    b1.price = 799.99;

    printf("Enter details of book2 - \n");
    scanf("%49[^\n] %f", b2.title, &b2.price);
    printf("\n");

    printf("Name of the book1 : %s\nPrice of the book1 : %.2f\n", b1.title, b1.price);
    printf("Name of the book2 : %s\nPrice of the book2 : %.2f", b2.title, b2.price);


    printf("\n");
    return 0;
}