#include <stdio.h>
#include <omp.h>

int main() {
    #pragma omp parallel
    {
        int s = omp_get_thread_num();
        printf("\nHello world");
        printf("\nthis is the thread number : %d\n", s);
    }
    return 0;
}

~                                                                                                                                      
