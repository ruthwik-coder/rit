#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char buffer[64];  // Small fixed buffer
    char *command = "ls -la";  // Dummy command; we'll overwrite this in exploit

    printf("Enter username: ");
    gets(buffer);  // UNSAFE: No bounds checking!

    printf("Welcome, %s!\n", buffer);
    printf("Running default command: %s\n", command);

    // Simulate some function return; in reality, we'd overflow to hijack here
    return 0;
}
