#include <stdio.h>

void greet() {
    char name[5];
    printf("Address of name[] in memory: %p\n", (void*)&name);
}

int main() {
    greet();
    return 0;
}
