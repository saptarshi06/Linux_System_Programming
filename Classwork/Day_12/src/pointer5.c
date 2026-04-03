#include <stdio.h>

int main(){
    int a[3] = {10,20,30};
    int *ptr;

    printf("\n Address of a[0] = %u and its value a[0] = %d", &a[0], a[0]);
    printf("\n Address of a[1] = %u and its value a[1] = %d", &a[1], a[1]);
    printf("\n Address of a[2] = %u and its value a[2] = %d", &a[2], a[2]);

    ptr = &a[0]; // base address

    /*
    printf("\nUsing ptr - a[0] = %u \t %u", ptr, *ptr);
    ptr++;
    printf("\nUsing ptr - a[1] = %u \t %u", ptr, *ptr);
    ptr++;
    printf("\nUsing ptr - a[2] = %u \t %u", ptr, *ptr);
    ptr++;
    printf("\nUsing ptr - a[3] = %u \t %u", ptr, *ptr); //out of bound value, garbage value
    */

    for(int i=0; i<3; i++, ptr++){
         printf("\nUsing ptr - a[%d] = %u \t %u",i, ptr, *ptr);
    }
    printf("\n");
    
    return 0;
    
}