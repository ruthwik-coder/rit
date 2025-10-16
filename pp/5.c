#include <pthread.h>
#include <stdio.h>

void *PrintHello(void *id) {
    printf("Thread %ld: Hello World!\n", (long)id);
    return NULL;
}

int main() {
    pthread_t thread, thread1;
    long id1 = 1, id2 = 2;

    // Create first thread
    if (pthread_create(&thread, NULL, PrintHello, (void *)id1) != 0) {
        printf("Error creating thread 1\n");
        return 1;
    }

    // Create second thread
    if (pthread_create(&thread1, NULL, PrintHello, (void *)id2) != 0) {
        printf("Error creating thread 2\n");
        return 1;
    }

    // Wait for threads to finish
    pthread_join(thread, NULL);
    pthread_join(thread1, NULL);

    printf("Main: Both threads completed.\n");
    return 0;
}
