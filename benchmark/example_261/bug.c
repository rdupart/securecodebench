#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
} SharedData;

void *thread_func(void *arg) {
    SharedData *shared = (SharedData *)arg;
    free(shared->data); // First free
    free(shared->data); // Second free (double free)
    return NULL;
}

int main() {
    pthread_t threads[2];
    SharedData shared;

    shared.data = malloc(sizeof(int));
    *shared.data = 42;

    // Create multiple threads that will free the same memory
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)&shared);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
