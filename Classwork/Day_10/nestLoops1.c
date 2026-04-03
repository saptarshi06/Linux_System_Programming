#include <stdio.h>

int main()
{

	int table, counter;
	/*
	for(table=2, counter=1; counter<11; counter++){
		printf("%d x %d = %d\n", table, counter, table*counter);
	}
	*/

	for(table=2; table <6; table++){
		printf("\nTable of %d \n",table);
		for(counter=1; counter<11; counter++){
			printf("%d x %d = %d\n", table, counter, table*counter);
		}
	}

	return 0;
}
