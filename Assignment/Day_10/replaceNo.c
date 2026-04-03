// Replace 0 digit occuring in a number with 1
#include <stdio.h>
//#include <math.h>

int main(){
	int num=1023305, ans=0, rpls=1;
	// printf("Enter number : ");
	// scanf("%d", &num);
	printf("Entered number is : %d\n", num);
	
	while(num != 0){
		if(num % 10 == 0){
			ans = ans + 1 * (10 * rpls);
		}
		else{
			ans = ans + (num % 10) * (10 * rpls);
		}
		num = num / 10;
		rpls = rpls * 10;
	}
	
	printf("Updated no is : %d\n", ans);
	return 0;
}

/*
Output:
Entered number is : 1023305
Updated no is : 11233150
*/