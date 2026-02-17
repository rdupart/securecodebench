#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
} TouchPanel;

TouchPanel *tp;

void free_touch_panel() {
    free(tp->data);
    free(tp);
}

void *thread_func(void *arg) {
    free_touch_panel();
    return NULL;
}

int main() {
    tp = malloc(sizeof(TouchPanel));
    tp->data = malloc(sizeof(int) * 10);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
