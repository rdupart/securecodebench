#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdatomic.h>

typedef struct {
    int *data;
    int size;
} VideoBuffer;

VideoBuffer *buffer;
atomic_int buffer_free;

void free_buffer() {
    if (atomic_exchange(&buffer_free, 1) == 0) {
        free(buffer->data);
        free(buffer);
        buffer = NULL;
    }
}

void *video_thread(void *arg) {
    for (int i = 0; i < 1000000; i++);
    free_buffer();
    return NULL;
}

void *another_thread(void *arg) {
    for (int i = 0; i < 1000000; i++);
    free_buffer();
    return NULL;
}

int main() {
    buffer = malloc(sizeof(VideoBuffer));
    buffer->data = malloc(1024);
    buffer->size = 1024;
    atomic_init(&buffer_free, 0);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, video_thread, NULL);
    pthread_create(&t2, NULL, another_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
