#include <stdio.h>

int add(int,int);
int substract(int,int);
int multiply(int,int);
int divide(int,int);
int operation(int (*func)(int,int),int,int);

int main(){
    	int a = 10, b = 5;
	printf("Numbers are %d %d\n", a,b);
    	printf("Addition: %d\n", operation(add, a, b));
    	printf("substraction: %d\n", operation(substract, a, b));
    	printf("Multiplication: %d\n", operation(multiply, a, b));
    	printf("Divition: %d\n", operation(divide, a, b));

    return 0;
}

int add(int a, int b){
	return a+b;
}

int substract(int a, int b){
	return a-b;
}

int multiply(int a, int b){
    return a * b;
}

int divide(int a, int b){
    if (b == 0){
        printf("Division by zero not allowed\n");
        return 0;
    }
    return a / b;
}

int operation(int (*func)(int, int), int x, int y){
    return func(x, y);
}
