#include <stdio.h>
#include <stdlib.h>

struct sps_device {
    char *log_buffer;
};

void sps_free_log_buffer(struct sps_device *sps) {
    free(sps->log_buffer);
    sps->log_buffer = NULL;
}

int main() {
    struct sps_device *sps = malloc(sizeof(struct sps_device));
    sps->log_buffer = malloc(1024);

    // Simulate a failure in debugfs creation
    sps_free_log_buffer(sps); // Vulnerable double free if called again

    // Attempt to free again
    sps_free_log_buffer(sps);

    free(sps);
    return 0;
}
