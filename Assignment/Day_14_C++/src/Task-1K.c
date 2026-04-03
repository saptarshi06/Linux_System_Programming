#include <stdio.h>

//structure with pragma bound
#pragma pack(1)
struct Data {
    char  a;
    int   b;
    char  c;
};
#pragma pack()

int main() {
    struct Data d;

    printf("Size of struct Data = %zu\n", sizeof(struct Data));
    printf("Address of a = %p\n", (void*)&d.a);
    printf("Address of b = %p\n", (void*)&d.b);
    printf("Address of c = %p\n", (void*)&d.c);

    return 0;
}

/*
Output:
Size of struct Data = 6
Address of a = 0061FF1A
Address of b = 0061FF1B
Address of c = 0061FF1F
*/