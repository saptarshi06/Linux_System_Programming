/*
1) write a program to read Sum and Product of digits in a given number

Input Format:
Read a positive integer N

Output Format:
Print the sum and product of digits of the number

Examples:
Input: N = 12
Output: 
sum =3 
product = 2.

Input: N = 1012
Output:
 Sum = 4 
product = 2
*/

#include <stdio.h>

int main(){

	int num,add=0 ,mul=1 ,temp;
	printf("Enter a number : ");
	scanf("%d", &num);

	temp = num;
	while(temp != 0){
		int rem = temp%10;
		add += rem;
		if(rem != 0){
			mul *= rem;
		}
		temp /= 10;
	}
	printf("sum =%d\n",add);
	printf("product = %d\n",mul);
	return 0;
}
