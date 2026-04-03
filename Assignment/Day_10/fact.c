#include <stdio.h>

int main(){

	// Necessary variables
	int num, fact=1;
	printf("Enter a number: ");
	scanf("%d", &num); // Input

	// Race condition checking
	if(num < 0){
		printf("Invalid number, no factorial\n");
		return 0;
	}
	else if(num == 0){
		printf("Factorial of 0 is 1\n");
		return 0;
	}
	else{
		for(int i=1; i<=num; i++){  // Main logic to calculate factorial
			fact = fact * i;
		}
	}

	// Printing output
	printf("Factorial of %d is %d\n", num, fact);
	return 0;
}

/*
Output:
Enter a number: 5
Factorial of 5 is 120
*/