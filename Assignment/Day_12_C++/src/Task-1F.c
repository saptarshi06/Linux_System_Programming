/*
Task 1F: Observe the location of stack
    Make two level function calls, with passing of parameters. Observe the address of the stack frames, 
    where the local variables are stored and how the SP and BP registers are manipulated and how the 
    return address is stored on the stack.
*/

#include <stdio.h>

// Function declaration
void func2(int b);
void func1(int a);


int main() {
    int m = 5;
    func1(m); // Function call
    return 0;
}

// Function definition
void func2(int b) {
    int y = b + 5;
    printf("Within func2: y = %d\n", y);
}

// Function definition
void func1(int a) {
    int x = a + 10;
    func2(x);
}

/*
Output:
    Within func2: y = 20
*/