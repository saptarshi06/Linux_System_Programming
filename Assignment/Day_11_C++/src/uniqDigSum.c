/*
4) Isha is playing with numbers and trying to write program to Check if the sum of distinct digits of two integers are equal

Output Format:
If  the sum of distinct digits of both the numbers are equal 
if true	print YES 
otherwise  print NO.

Examples:
Input: 
 2452
 9222
Output:
 YES

Input
121
3035
Output:
 NO
*/

#include <stdio.h>
int unique_digit_sum(int );

int main(){
    int num1, num2;
    scanf("%d", &num1);
    scanf("%d", &num2);

    if(unique_digit_sum(num1) == unique_digit_sum(num2)){
        printf("YES\n");
    }
    else{
        printf("NO\n");
    }
}

int unique_digit_sum(int num){
    int check[10] = {0};
    int sum = 0;

    while(num != 0){
        int digit = num%10;
        check[digit] += 1;
        num /= 10;
    }
    for(int i=0; i<10; i++){
        if(check[i]>=1){
            sum += i;
        }
    }
    return sum;
}