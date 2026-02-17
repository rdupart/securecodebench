#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int data;
} perf_struct;

perf_struct *shared_struct = NULL;
pthread_mutex_t lock;

void *thread_func(void *arg) {
    if (shared_struct) {
        free(shared_struct); // Attempt to trigger double free
        shared_struct = NULL;
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    shared_struct = malloc(sizeof(perf_struct));
    shared_struct->data = 42;

    pthread_create(&thread1, NULL, thread_func, NULL);
    pthread_create(&thread2, NULL, thread_func, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}
