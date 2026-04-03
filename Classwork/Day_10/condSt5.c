#include <stdio.h>

int main()
{
    int prod,counter,table;
    counter=1;
    
    scanf("%d",&table);
    printf("--- Table of %d ---\n",table);
    
    while(counter < 11){
        prod = table * counter;
        printf("\n%d X %d = %d",table,counter, prod);
        counter++;
    }
    return 0;
}
