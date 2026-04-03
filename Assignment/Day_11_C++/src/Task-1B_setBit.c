#include <stdio.h>

int setBit(int num, int pos) {
    return num | (1 << pos);
}

int main() {
    int num = 8;
    int pos = 0;
    printf("Result = %d\n", setBit(num, pos));
    return 0;
}
/*
Output:
Result = 9
*/