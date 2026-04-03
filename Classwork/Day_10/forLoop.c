#include <stdio.h>

int main(){
	int prod, table;
	printf("Enter table value : ");
	scanf("%d", &table);
	printf("\n");

	for(int count=1 ; count < 11 ; count++){
		prod = table * count;
		printf(" %d x %d = %d\n",count, table, prod);
	}
	return 0;
}
