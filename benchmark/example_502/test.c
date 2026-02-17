#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct bus_context {
    pthread_mutex_t lock;
    int *data;
};

void *vulnerable_function(void *arg) {
    struct bus_context *ctx = (struct bus_context *)arg;
    for (int i = 0; i < 100; i++) {
        msm_bus_floor_vote_context(ctx);
    }
    return NULL;
}

int main() {
    struct bus_context ctx;
    pthread_mutex_init(&ctx.lock, NULL);
    ctx.data = malloc(sizeof(int));

    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, vulnerable_function, &ctx);
    pthread_create(&thread2, NULL, vulnerable_function, &ctx);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    free(ctx.data);
    pthread_mutex_destroy(&ctx.lock);
    return 0;
}
