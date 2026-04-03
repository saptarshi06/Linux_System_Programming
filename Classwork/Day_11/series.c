#include <stdio.h>

int main(){
	for(int i=1; i<=10; i++){
		printf("%d,", i*i-1);
	}

	// int first_element = -1, diff = 1;
	// for(int i=-1; i<9; i++){
	// 	first_element += diff;
	// 	printf("%d,", first_element);
	// 	diff += 2;
	// }
	return 0;
}
