#include <stdio.h>

int main(){

	char name[20] = "saptarshi";
	int *ptr;

	ptr = &name[0];

	printf("Address of name : %u\n", &name[0]);
	printf("Address of ptr : %u\n", &ptr);

	return 0;
}
