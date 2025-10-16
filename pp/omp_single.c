#include <stdio.h>
#include <omp.h>

// Function that only one thread should execute
void my_function() {
    printf("This function is executed by thread %d\n", omp_get_thread_num());
}

int main() {
    printf("Starting OpenMP program...\n");
    
    #pragma omp parallel num_threads(4) // Launch 4 threads
    {
        printf("Hello from thread %d\n", omp_get_thread_num());

        // Only one thread executes this block
        #pragma omp single
        {
            my_function();
        }

        printf("Thread %d completed work\n", omp_get_thread_num());
    }

    printf("OpenMP program finished.\n");
    return 0;
}
