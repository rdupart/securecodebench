#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
    int size;
} VideoBuffer;

VideoBuffer *buffer;

void free_buffer() {
    if (buffer) {
        free(buffer->data);
        free(buffer);
        buffer = NULL;
    }
}

void *video_thread(void *arg) {
    free_buffer();
    return NULL;
}

void *another_thread(void *arg) {
    free_buffer();
    return NULL;
}

int main() {
    buffer = malloc(sizeof(VideoBuffer));
    buffer->data = malloc(1024);
    buffer->size = 1024;

    pthread_t t1, t2;
    pthread_create(&t1, NULL, video_thread, NULL);
    pthread_create(&t2, NULL, another_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL); // This can trigger the double free

    return 0;
}
