#include <stdio.h>

int main(){

	int arr[5];
	for(int i=0; i<5; i++){
		arr[i]=i+2;
	}

	for(int i=0; i<5; i++){
		printf("%d element : %d\n", i+1, arr[i]);
	}
	return 0;
}
