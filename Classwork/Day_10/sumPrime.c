#include <stdio.h>

int prime(int);

int main(){

	int limit, res=0;
	printf("Enter the maximum limit : ");
	scanf("%d", &limit);

	for(int num=1; num<=limit; num++){
		if(prime(num)){
			res += num;
		}
	}

	printf("Sum of prime numbers till %d is : %d\n", limit,res);
	return 0;
}

int prime(int num){
	if(num < 2){
		return 0;
	}
	for(int i=2; i*i<=num; i++){
		if(num % i == 0){
			return 0;
		}
	}
	return 1;
}
