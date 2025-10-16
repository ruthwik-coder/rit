
#include <stdio.h>
#include <sys/types.h>
#include <stdio.h>
#include <omp.h>

// Global variable declared as threadprivate
int thread_specific_data;

#pragma omp threadprivate(thread_specific_data)

int main() {
	
    while(1) 
       fork();    
    #pragma omp parallel num_threads(4)
    {
        // Each thread gets its own copy of thread_specific_data
        thread_specific_data = omp_get_thread_num();
        printf("Thread %d: thread_specific_data = %d\n", omp_get_thread_num(), thread_specific_data);
    }

    #pragma omp parallel num_threads(4)
    {
        // The value persists for each thread
        printf("Thread %d (second parallel region): thread_specific_data = %d\n", omp_get_thread_num(), thread_specific_data);
    }

    return 0;
}



