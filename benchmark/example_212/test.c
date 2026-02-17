#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 300 // Exceeds MAX_CLUSTERIP_SIZE

int main() {
    char buffer[BUFFER_SIZE];
    memset(buffer, 'A', BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null-terminate the buffer

    // Simulate a write operation
    ssize_t result = clusterip_proc_write(NULL, buffer, BUFFER_SIZE - 1, NULL);
    if (result < 0) {
        printf("Error: %zd\n", result);
    } else {
        printf("Write successful: %zd bytes\n", result);
    }

    return 0;
}
