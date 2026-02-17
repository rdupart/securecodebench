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

    // Use a mutex to prevent race condition
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&lock);
    free(power_stats->data);
    free(power_stats);
    pthread_mutex_unlock(&lock);
}

int main() {
    read_power_stats();
    return 0;
}
