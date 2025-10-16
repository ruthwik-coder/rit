#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 5000 // Size of the square matrix (N x N)

// Function to initialize matrix with random values
void init_matrix(double mat[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            mat[i][j] = rand() % 10; // random values 0-9
        }
    }
}

int main() {
    static double A[N][N], B[N][N], C[N][N];

    // Initialize matrices A and B
    init_matrix(A);
    init_matrix(B);
    printf("Matrix multiplication of size %dx%d\n", N, N);

    // Try with different thread counts
    for (int t = 50; t <= 1000; t *= 2) { // 1, 2, 4, 8 threads
        // Reset result matrix C
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                C[i][j] = 0.0;
            }
        }

        double start = omp_get_wtime(); // start time

        // The core parallel matrix multiplication loop
        #pragma omp parallel for num_threads(t) collapse(2)
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                double sum = 0.0;
                for (int k = 0; k < N; k++) {
                    sum += A[i][k] * B[k][j];
                }
                C[i][j] = sum;
            }
        }

        double end = omp_get_wtime(); // end time
        printf("Threads: %d | Time: %f seconds\n", t, end - start);
    }
    return 0;
}
