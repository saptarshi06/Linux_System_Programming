#include <stdio.h>

// Function to get bit at a specific position
int getBit(int num, int pos) {
    return (num >> pos) & 1;
}

int main() {
    int num = 10;
    int pos = 1;
    printf("Bit at position %d = %d\n", pos, getBit(num, pos));
    return 0;
}

/*
Output:
Bit at position 1 = 1
*/