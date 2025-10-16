// C program that demonstrates register keyword can be used
// with pointer variables

#include <stdio.h>

int main()
{
    // Declaring an integer variable 'i' and initializing it
    // with 10
    int i = 10;

    // Declaring a register pointer variable 'a' and
    // assigning the address of 'i' to it
    
    register int a = 10;
    register int a2 = 10;
    register int a3 = 10;
    register int a4 = 10;
    register int a5 = 10;
    register int a6 = 10;
    register int a7 = 10;
    register int a8 = 10;
    printf("%d", i);
    getchar();
    return 0;
}
