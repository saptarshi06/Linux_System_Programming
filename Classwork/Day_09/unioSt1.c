#include <stdio.h>

int main(){
	char ch1;
	//ch1 = getchar();
	ch1 = getc(stdin); //instead stdin we can use file pointer

	//putchar(ch1);
	putc(ch1, stdout); //instead stdout we can use file pointer
	printf("\n");
	
	return 0;
}
