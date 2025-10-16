#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Structure to pass parameters to the mergeSort thread function
typedef struct {
    int *arr;
    int left;
    int right;
} SortParams;

// Function to merge two sorted subarrays into a single sorted array
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1; // Size of left subarray
    int n2 = right - mid;    // Size of right subarray

    // Temporary arrays for left and right subarrays
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    // Copy data to temporary arrays
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Merge the temporary arrays back into arr[left..right]
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements of L[], if any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy remaining elements of R[], if any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    // Free temporary arrays
    free(L);
    free(R);
}

// Thread function for mergeSort
void *mergeSort(void *arg) {
    SortParams *params = (SortParams *)arg;
    int *arr = params->arr;
    int left = params->left;
    int right = params->right;

    if (left < right) {
        int mid = left + (right - left) / 2;

        // Create parameters for left and right subarrays
        SortParams leftParams = {arr, left, mid};
        SortParams rightParams = {arr, mid + 1, right};

        pthread_t leftThread, rightThread;

        // Create threads for left and right halves
        int leftResult = pthread_create(&leftThread, NULL, mergeSort, &leftParams);
        int rightResult = pthread_create(&rightThread, NULL, mergeSort, &rightParams);

        if (leftResult != 0 || rightResult != 0) {
            fprintf(stderr, "Thread creation failed\n");
            exit(1);
        }

        // Wait for both threads to complete
        pthread_join(leftThread, NULL);
        pthread_join(rightThread, NULL);

        // Merge the sorted halves
        merge(arr, left, mid, right);
    }

    return NULL;
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int n = 10; // Array size
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 33, 45, 78}; // Sample array

    printf("Original array: ");
    printArray(arr, n);

    // Record start time
    clock_t start_time = clock();

    // Set up parameters for the initial mergeSort call
    SortParams params = {arr, 0, n - 1};

    // Create a thread for the top-level mergeSort
    pthread_t mainThread;
    if (pthread_create(&mainThread, NULL, mergeSort, &params) != 0) {
        fprintf(stderr, "Main thread creation failed\n");
        return 1;
    }

    // Wait for the main thread to complete
    pthread_join(mainThread, NULL);

    // Record end time
    clock_t end_time = clock();

    printf("Sorted array: ");
    printArray(arr, n);
    printf("Time taken: %f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}
