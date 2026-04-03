// Minutes to hours and minutes conversion
#include <stdio.h>

int main(){
	int minute, res_hr, res_min;
	printf("Enter total minutes : ");
	scanf("%d", &minute);

	res_hr = minute / 60;
	res_min = minute % 60;

	printf("Total %d hours and %d minutes\n", res_hr, res_min);
	return 0;
}
