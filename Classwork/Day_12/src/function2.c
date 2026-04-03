/*
    Pass by value and pass by referrence
*/

#include <stdio.h>

void func_pass_by_value(int a){
    printf("Within function [func_pass_by_value] a=%d", a);
    a=20;
    printf("Within function [func_pass_by_value] a=%d", a);
}

void func_pass_by_ptr(int *a){
    printf("Within function [func_pass_by_ptr] a=%d", a);
    *a=20;
    printf("Within function [func_pass_by_ptr] a=%d", a);
}

/* This passing by address wont work in c
void func_pass_by_ref(int &a){
    printf("Within function [func_pass_by_ref] a=%d", a);
    a=20;
    printf("Within function [func_pass_by_ref] a=%d", a);
}
*/

int main(){
    int val=10;
    printf("Entered value : %d", val);
    func_pass_by_value(val);
    func_pass_by_ptr(val);
    printf("After function execution : %d", val);
}