#include <stdio.h>
#include <omp.h>

int main() {
    omp_set_num_threads(4);
    int A[5], B[5], C[5];
    int i;

    for(i = 0; i < 5; i++) {
        A[i] = i;
        B[i] = i * 2;
    }

    #pragma omp parallel for
    for(i = 0; i < 5; i++) {
        int tid = omp_get_thread_num();
        C[i] = A[i] + B[i];
        printf("Thread %d: C[%d] = %d\n", tid, i, C[i]);
    }

    return 0;
}


