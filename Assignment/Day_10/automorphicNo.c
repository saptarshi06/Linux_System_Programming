// An automorphic number is a number whose squares ends in the same digit as 
// the original number itself
#include <stdio.h>

int main(){

	//Number input
	int num;
	printf("Enter a number : ");
	scanf("%d", &num);

	//Logic for automorphic number
	if((num * num) % 10 == (num % 10)){
		printf("%d is a Automorphic Number\n", num);
	}
	else{
		printf("%d is not a Automorphic Number\n", num);
	}
	return 0;
}

/*
Output:
Enter a number : 21
21 is a Automorphic Number

Enter a number : 44
44 is not a Automorphic Number
*/