// Link section
#include <stdio.h>

// Definition section
#define pi 3.142

// Global decleration section
int add(int, int); // prototyping for function

// Global variable
int result = 0;

// main function
int main(){
    // local decleration section
    int v1, v2;

    //executable section
    scanf("%d%d", &v1, &v2);
    printf("Variable value assigned\n");

    // function call
    result = add(v1,v2);
    printf("addition of two numbers is: %d", result);
    return 0;

}

// Definition of function
int add(int no1, int no2){
    // Local dec section
    int r;

    //executable section
    r = no1+no2;

    return r;
}

