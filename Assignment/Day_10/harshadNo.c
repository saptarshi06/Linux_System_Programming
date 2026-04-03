// A harshad number is a positive integer that is perfectly divisible by the 
// sum of it's own digits in a given base [usually 10]

#include<stdio.h>

int sum_digit(int ); //Function declaration

int main(){

	int num, sum;
	printf("Enter a number to be checked as a harshad number : ");
	scanf("%d", &num);   // Input logic
	sum = sum_digit(num); // Function call

	if(num % sum == 0){
		printf("%d is a harshad number\n", num);
	}
	else{
		printf("%d is not a harshad number\n", num);
	}
	return 0;
}

int sum_digit(int number){  //Function definition

	int sum = 0;
	while(number != 0){
		int rem = number % 10;
		sum += rem;
		number = number / 10;
	}
	return sum;
}

/*
Output:
Enter a number to be checked as a harshad number : 1221
1221 is not a harshad number
*/