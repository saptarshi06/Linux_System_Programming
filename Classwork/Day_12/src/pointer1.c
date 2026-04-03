#include <stdio.h>

int main(){

	int a=10;
	int *ptr;

	printf("\n address of a = %u and it's value is: %d", &a, a);

	printf("\n Contents of a using name = %d", a);
	printf("\n Contents of a using address = %d", *(&a));

	ptr = &a;
	printf("\n Address of ptr = %u", &ptr);


	/*
	char *ptr1;
	int *ptr2;

	printf("\nSize of ptr1: %d", sizeof(ptr1));
	printf("\nSize  of ptr2: %d", sizeof(ptr2));

	*/

	printf("\n");
	return 0;
}
