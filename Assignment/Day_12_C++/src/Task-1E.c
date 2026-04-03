/*
Task 1E: Operation with double pointers. Learn to modify the data using a double pointer.
*/
#include <stdio.h>

int main() {
    int x = 10;
    int *p = &x;
    int **pp = &p; //double pointer storing memory address of another pointer

    printf("Before changing value: x = %d\n", x);

    **pp = 25;   //modifying x using double pointer
    printf("After changing value: x = %d\n", x);

    return 0;
}

/*
Output:
    Before changing value: x = 10
    After changing value: x = 25
*/