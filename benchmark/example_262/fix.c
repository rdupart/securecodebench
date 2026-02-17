#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
} TouchPanel;

TouchPanel *tp;
pthread_mutex_t lock;

void free_touch_panel() {
    pthread_mutex_lock(&lock);
    if (tp) {
        free(tp->data);
        free(tp);
        tp = NULL; // Prevent double free
    }
    pthread_mutex_unlock(&lock);
}

void *thread_func(void *arg) {
    free_touch_panel();
    return NULL;
}

int main() {
    tp = malloc(sizeof(TouchPanel));
    tp->data = malloc(sizeof(int) * 10);
    pthread_mutex_init(&lock, NULL);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}
