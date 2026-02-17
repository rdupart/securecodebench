#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
    pthread_mutex_t lock; // Mutex to protect access
} SharedData;

void *thread_func(void *arg) {
    SharedData *shared = (SharedData *)arg;

    pthread_mutex_lock(&shared->lock);
    if (shared->data != NULL) {
        free(shared->data);
        shared->data = NULL; // Prevent double free
    }
    pthread_mutex_unlock(&shared->lock);
    return NULL;
}

int main() {
    pthread_t threads[2];
    SharedData shared;

    shared.data = malloc(sizeof(int));
    *shared.data = 42;
    pthread_mutex_init(&shared.lock, NULL);

    // Create multiple threads that will safely free the same memory
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)&shared);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&shared.lock);
    return 0;
}
