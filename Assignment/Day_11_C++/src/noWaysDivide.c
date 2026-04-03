#include <stdio.h>

int main(){
    int testcase, integer, count=0;
    
    scanf("%d", &testcase);
START:
    scanf("%d", &integer);

    if(integer < 0){
        printf("Invalid number, enter positive number\n");
        goto START;
    }

    for (int a = 1; a <= integer; a++) {
        for (int b = a; b <= integer; b++) {
            for (int c = b; c <= integer; c++) {
                int d = integer - (a + b + c);
                //to maintain a<=b<=c<=d order
                if(d < c){
                    continue;
                }
                if(d > 0){
                    //printf("%d+%d+%d+%d=%d\n",a,b,c,d,integer);
                    count++;
                }
            }
        }
    }

    printf("%d\n", count);
    return 0;
}