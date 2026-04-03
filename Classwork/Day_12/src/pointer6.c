#include <stdio.h>

int main(){

    int a[3] = {10,20,30};
    int *ptr;

    printf("\na[0]=%d", a[0]);
    printf("\n[Using ptr array] a[0] = %d", *(a+0));
    printf("\n[nUsing ptr array] a[1] = %d", *(a+1));
    printf("\n[nUsing ptr array] a[2] = %d", *(a+2));

    ptr = &a[0];
    printf("\n[using ptr] a[0] = %d", *ptr);
    ptr++;
    printf("\n[using ptr] a[0] = %d", *ptr);
    ptr++;
    printf("\n[using ptr] a[0] = %d", *ptr);
    ptr++;

    //ptr = &*(a);

    ptr = a;
    printf("\n[using ptr expression] a[0] = %d", *(ptr+0));
    printf("\n[using ptr expression] a[1] = %d", *(ptr+1));
    printf("\n[using ptr expression] a[2] = %d", *(ptr+2));

    printf("\n[using ptr as array] a[0] = %d", ptr[0]);
    printf("\n[using ptr as array] a[1] = %d", ptr[1]);
    printf("\n[using ptr as array] a[2] = %d", ptr[2]);



    printf("\n");
    return 0;
}