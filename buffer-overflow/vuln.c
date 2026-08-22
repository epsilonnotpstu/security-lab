#include <stdio.h>
#include <string.h>

void greet() {
    char name[5];
    printf("Enter name: ");
    strcpy(name, "Rakib Hossain");
    printf("Hello, %s\n", name);
}

int main() {
    printf("Before greet()\n");
    greet();
    printf("After greet() - if you see this, return address was safe\n");
    return 0;
}
