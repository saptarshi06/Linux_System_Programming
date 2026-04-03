/*
3) Program to Check if product of digits of a number at even and odd places is equal.
Input: 

2841
Output:
 Yes

Input: 

4324
Output: 
No
*/
#include <stdio.h>

int main(){
    int num, prod_o=1, prod_e=1, pos=1, temp;
    //printf("Enter a number : ");
	scanf("%d", &num);

	temp = num;
	// checks for negative number
	if(temp < 0){
		temp = -temp;
	}

    while(temp != 0){
        int digit = temp % 10;
        if(pos %2 == 1){
            prod_o *= digit;
            //printf("%d\n",prod_o);
        }
        else{
            prod_e *= digit;
            //printf("%d\n",prod_e);
        }
        temp /= 10;
        pos++;
    }

    if(prod_o == prod_e){
		printf("Yes\n");
	}
	else{
		printf("No\n");
	}

    return 0;
}