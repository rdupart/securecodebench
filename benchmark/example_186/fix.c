#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
    int size;
    pthread_mutex_t lock;
} grant_table_t;

grant_table_t *grant_table;

void free_grant_table() {
    if (grant_table) {
        pthread_mutex_lock(&grant_table->lock);
        free(grant_table->data);
        free(grant_table);
        grant_table = NULL;
        pthread_mutex_unlock(&grant_table->lock);
    }
}

void *thread_func(void *arg) {
    pthread_mutex_lock(&grant_table->lock);
    free_grant_table();
    grant_table = malloc(sizeof(grant_table_t));
    grant_table->data = malloc(10 * sizeof(int));
    grant_table->size = 10;
    pthread_mutex_unlock(&grant_table->lock);
    return NULL;
}

int main() {
    pthread_t t1, t2;
    grant_table = malloc(sizeof(grant_table_t));
    grant_table->data = malloc(10 * sizeof(int));
    grant_table->size = 10;
    pthread_mutex_init(&grant_table->lock, NULL);

    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    free_grant_table();
    pthread_mutex_destroy(&grant_table->lock);
    return 0;
}
