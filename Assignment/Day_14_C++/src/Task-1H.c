#include <stdio.h>

void demoFunction();

int main() {
    demoFunction();
    return 0;
}

// Using predefined macors
void demoFunction() {
    printf("File   : %s\n", __FILE__);
    printf("Line   : %d\n", __LINE__);
    printf("Func   : %s\n", __func__);
    printf("Date   : %s\n", __DATE__);
    printf("Time   : %s\n", __TIME__);
}

/*
Output:
File   : macro.c
Line   : 12
Func   : demoFunction
Date   : Feb  1 2026
Time   : 20:05:06
*/