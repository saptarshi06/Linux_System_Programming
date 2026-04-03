/*
Reverse a given num
     i/p
	num 12345
     o/p
     num 54321
*/
#include <stdio.h>

int main() {
    int num, rev = 0;
    scanf("%d", &num);
    int neg = 1;

    if(num < 0){
        neg = -1;
        num = -num;
    }

    while(num != 0) {
        int digit = num % 10;
        rev = rev * 10 + digit;
        num /= 10;
    }

    if(neg == -1){
        printf("%d\n", -rev);
        return 0;
    }
    
    printf("%d\n", rev);
    return 0;
}