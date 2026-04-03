/*
-------------- pre defined macros -----------------
*/

#include <stdio.h>

int main(){

    printf("\nDemo on predefined macros\n");
    printf("\nName of file: %s\n", __FILE__);
    printf("\nLine no: %d", __LINE__);
    printf("\nDate: %d", __DATE__);
    printf("\nTIme: %s", __TIME__);

}