#include <stdio.h>
#include <omp.h>

// Global variable (shared by default)
int g = 5;

// Make another global variable threadprivate
int tp = 5;
#pragma omp threadprivate(tp)

int main() {
    printf("Initial values: g = %d, tp = %d\n\n", g, tp);

    printf("=== Case 1: No clause (shared variable) ===\n");
    #pragma omp parallel
    {
        g = omp_get_thread_num();  // all threads write to same variable
        printf("Thread %d: g = %d (shared)\n", omp_get_thread_num(), g);
    }

    printf("After Case 1: g = %d (shared final value)\n\n", g);


    printf("=== Case 2: Using private clause ===\n");
    #pragma omp parallel private(g)
    {
        g = omp_get_thread_num();  // private copy per thread
        printf("Thread %d: g = %d (private)\n", omp_get_thread_num(), g);
    }

    printf("After Case 2: g = %d (main copy unchanged)\n\n", g);


    printf("=== Case 3: Using threadprivate ===\n");
    #pragma omp parallel
    {
        tp = omp_get_thread_num();  // each thread has its own copy
        printf("Thread %d: tp = %d (threadprivate)\n", omp_get_thread_num(), tp);
    }

    printf("\n--- Second parallel region ---\n");
    #pragma omp parallel
    {
        printf("Thread %d: tp = %d (threadprivate persists)\n", omp_get_thread_num(), tp);
    }

    return 0;
}