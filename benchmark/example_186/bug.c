#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
    int size;
} grant_table_t;

grant_table_t *grant_table;

void free_grant_table() {
    if (grant_table) {
        free(grant_table->data);
        free(grant_table);
        grant_table = NULL;
    }
}

void *thread_func(void *arg) {
    free_grant_table();
    // Simulate some processing
    grant_table = malloc(sizeof(grant_table_t));
    grant_table->data = malloc(10 * sizeof(int));
    grant_table->size = 10;
    return NULL;
}

int main() {
    pthread_t t1, t2;
    grant_table = malloc(sizeof(grant_table_t));
    grant_table->data = malloc(10 * sizeof(int));
    grant_table->size = 10;

    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    free_grant_table();
    return 0;
}
