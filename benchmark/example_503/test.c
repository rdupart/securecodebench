#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *data;
    int size;
} PowerStats;

PowerStats *power_stats;

void *trigger_vulnerability(void *arg) {
    read_power_stats();
    return NULL;
}

void read_power_stats() {
    power_stats = malloc(sizeof(PowerStats));
    if (!power_stats) return;

    power_stats->data = malloc(sizeof(int) * 10);
    if (!power_stats->data) {
        free(power_stats);
        return;
    }

    // Simulate race condition
    pthread_create(&(pthread_t){}, NULL, trigger_vulnerability, NULL);
    free(power_stats->data);
    free(power_stats);
}

int main() {
    read_power_stats();
    return 0;
}
