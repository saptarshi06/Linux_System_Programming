#include <stdio.h>

int fact(int );

int main(){
    int num = 5;
    int ret = fact(num);
    printf("\nReturn value: %d", ret);

    printf("\n");
    return 0;
}

int fact(int n){
    int ret = 1;
    if(n == 0){
        return 1;
    }
    ret = n * fact(n-1);
    printf("\nn = %d\nret = %d", n, ret);
    return ret;
}