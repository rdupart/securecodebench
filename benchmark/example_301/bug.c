#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_debug_log_event(int log_length, const char *log_data) {
    // Vulnerable code: no check on log_length before allocation
    char *buffer = malloc(log_length);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    // Simulate processing the log data
    memcpy(buffer, log_data, log_length);
    printf("Processed log: %s\n", buffer);
    free(buffer);
}

int main() {
    // Simulate a debug log event with a large length
    int log_length = INT_MAX; // This can cause an integer overflow
    const char *log_data = "Debug log data";
    process_debug_log_event(log_length, log_data);
    return 0;
}
