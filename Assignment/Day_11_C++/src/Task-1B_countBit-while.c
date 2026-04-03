#include <stdio.h>

// Function declaration
int countSetBits(int n) {
    int count = 0;
    while (n > 0) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

int main() {
    int num = 10;
    printf("Set bits = %d\n", countSetBits(num)); // Print logic with function call
    return 0;
}

/*
Output:
Set bits = 2
*/