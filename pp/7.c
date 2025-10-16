#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void sequential_merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        sequential_merge_sort(arr, left, mid);
        sequential_merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void parallel_merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        #pragma omp task shared(arr) if (right - left > 1000)
        parallel_merge_sort(arr, left, mid);

        #pragma omp task shared(arr) if (right - left > 1000)
        parallel_merge_sort(arr, mid + 1, right);

        #pragma omp taskwait

        merge(arr, left, mid, right);
    }
}

int main() {
    int n = 1000000;
    int max_threads = omp_get_max_threads();

    int *arr_seq = malloc(n * sizeof(int));
    int *arr_par = malloc(n * sizeof(int));

    // Initialize arrays with the same random values
    for (int i = 0; i < n; i++) {
        int val = rand();
        arr_seq[i] = val;
        arr_par[i] = val;
    }

    double start, end;

    // Sequential merge sort timing
    start = omp_get_wtime();
    sequential_merge_sort(arr_seq, 0, n - 1);
    end = omp_get_wtime();
    double seq_time = end - start;
    printf("Sequential merge sort time: %f seconds\n", seq_time);

    printf("Threads\tParallel Time\tSpeedup\n");

    // Test for different numbers of threads
    for (int t = 1; t <= max_threads; t++) {
        // Copy original data to arr_par to sort again
        for (int i = 0; i < n; i++) {
            arr_par[i] = arr_seq[i];
        }

        omp_set_num_threads(t);

        start = omp_get_wtime();
        #pragma omp parallel
        {
            #pragma omp single
            parallel_merge_sort(arr_par, 0, n - 1);
        }
        end = omp_get_wtime();

        double par_time = end - start;
        double speedup = seq_time / par_time;

        printf("%d\t%f\t%f\n", t, par_time, speedup);
    }

    free(arr_seq);
    free(arr_par);

    return 0;
}
