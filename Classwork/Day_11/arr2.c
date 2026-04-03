#include <stdio.h>
#define ROW  3
#define COL  2

int main(){
	int i, j;
	int arr[ROW][COL] = {1,2,3,4,5,6};

	for(i=0, j=0; (i<ROW) && (j<COL); i++, j++){
		printf("arr[%d][%d] element : %d\n", i, j, arr[i][j]);
	}

	return 0;
}
