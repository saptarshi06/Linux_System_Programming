#include <stdio.h>

int main(){

	char name[20] = "saptarshi";
	char *ptr;

	ptr = &name[0];

	printf("Name : %s \nName (using ptr): %c\n", name, *ptr);
	//ptr++;

	printf("Name: %s\n", ptr);
	printf("Name: %s\n", name);

	return 0;
}
