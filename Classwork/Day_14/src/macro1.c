#include <stdio.h>
#define PI 3.14
#define CUBE(X) (X*X*X)
#define SQUARE(X) ((X)*(X))

int main(){
    printf("%f\n", PI);
    float a=PI;
    printf("%f\n", a);
    int area = CUBE(2);
    printf("%d\n", area);
    printf("%d\n", SQUARE(10+2));

    return 0;
}