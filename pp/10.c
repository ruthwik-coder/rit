#include <stdio.h>
#include <omp.h>

int main() {
    int i;
    int sum = 0;
    int partial_sum; // This will be private to each thread

    #pragma omp parallel for private(partial_sum)
    for (i = 0; i < 100; i++) {
        partial_sum = i; // Each thread has its own partial_sum
        // ... perform some calculations with partial_sum ...
        // Note: sum should be handled with a reduction or critical section if modified
    }

    printf("Sum: %d\n", sum); // sum would be 0 in this example as it's not accumulated
    return 0;
}
