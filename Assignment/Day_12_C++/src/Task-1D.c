/*
Task 1D: Define a pointer initialized with string constant. Observe using gdb, 
the address where pointer is stored, the address contained the pointer where 
the string is stored. Observe are they in different areas of data storage 
classes (stack, data section etc.).
*/
#include <stdio.h>

// Global variable declaration
int global = 100;

int main() {
		// Pointer initialized with string constant
    	const char *ptr = "Hello World";

		printf("%d\n", global);
    	printf("%s\n", ptr);
    	return 0;
}

/*
Output:
	100
	Hello World
*/
