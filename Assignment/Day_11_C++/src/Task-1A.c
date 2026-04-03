/*
Task 1A: Observe layout of data in memory using gdb
Define variables of different types initialized with predefined data. 
The variables should be local variables, global variables, static variables, 
constants. Put a break point in gdb on main function and observe the memory 
layout of the variables in memory. Understand stack and heap memory areas.
*/

#include <stdio.h>
#include <stdlib.h>

// Global variables
int global_var = 100;
static int global_static_var = 200;
const int global_const_var = 300;

int main() {

    // Local variables
    int local_var = 10;
    static int local_static_var = 20;
    const int local_const_var = 30;

    // Printing
    printf("%d\n", local_var);
    printf("%d\n", global_var);
    return 0;
}

/*
Output:
10
100
*/