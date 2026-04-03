#include <stdio.h>

void f1(){
    printf("f1\n");
}
void f2(){
    printf("f2\n");
}
void f3(){
    printf("f3\n");
}
void testing(void (*f)()){
    printf("\nHello ");
    (*f)();
}
int main(){
    // f1();
    // f2();
    // f3();
   
    //declaring function pointer
    void (*fptr[3])();

    fptr[0] = f1;
    fptr[1] = f2;
    fptr[2] = f3;

    for(int i=0; i<3; i++){
        testing(fptr[i]);
    }
    return 0;
    
}

