#include <stdio.h>

int toggleBit(int num, int pos) {
    return num ^ (1 << pos);
}

int main() {
    int num = 10;
    int pos = 1;
    printf("Result = %d\n", toggleBit(num, pos));
    return 0;
}

/*
Output:
Result = 8
*/