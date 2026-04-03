#include <stdio.h>

int rec_func(int );

int main(){
    int val =  10;
    int res = rec_func(val);
    printf("\nReturn val: %d\n", res);

    return 0;
}

int rec_func(int n){

    //printing every recursive call passed value
    //printf("\nn = %d\n", n);
    if(n == 5){
        return 100;
    }
    n = n-1;
    int t = rec_func(n);
    printf("\nt = %d \t n = %d\n", t, n);
    return n;

}