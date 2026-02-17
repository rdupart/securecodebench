#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
    int size;
} PowerStats;

PowerStats *power_stats;

void read_power_stats() {
    power_stats = malloc(sizeof(PowerStats));
    if (!power_stats) return;

    power_stats->data = malloc(sizeof(int) * 10);
    if (!power_stats->data) {
        free(power_stats);
        return;
    }

    // Simulate race condition
    if (pthread_create(&(pthread_t){}, NULL, (void *(*)(void *))free, power_stats->data) != 0) {
        free(power_stats->data);
        free(power_stats);
        return;
    }

    // Double free if the thread runs before we free power_stats
    free(power_stats);
}

int main() {
    read_power_stats();
    return 0;
}
