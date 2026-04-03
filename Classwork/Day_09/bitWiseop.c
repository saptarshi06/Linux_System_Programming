#include <stdio.h>
int main(){
	int a = 5;
	int left_shift_res = a>>1;
	int right_shift_res = a<<1;
	int not_res = ~a; //not of a value, very large value
	
		
	printf("Value before any operation: %d\n", a);	
	printf("Res left shift: %d\n", left_shift_res);
	printf("Res right shift: %d\n", right_shift_res);
	printf("Res bit wise not op [very large value that's why coming negative, int value unable to sotore it]: %d\n", not_res);
	
	printf("\n-- Bit wise and, or, xor --\n");
	
	int d=3, b=2;
	printf("Values before any operation: %d, %d\n",d,b);
	int res_and = d & b;
	int res_or = d|b;
	int res_xor = d^b;
	printf("Res bit wise and: %d\n", res_and);
	printf("Res bit wise or: %d\n", res_or);
	printf("Res bit wise xor: %d\n", res_xor);
	
	return 0;
}
