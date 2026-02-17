#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_heartbeat(unsigned char *payload, size_t payload_length) {
    size_t buffer_length = payload_length + 3; // Incorrect length calculation
    unsigned char *buffer = malloc(buffer_length);
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate copying data into the buffer
    memcpy(buffer, payload, payload_length); // Potential buffer over-read

    // Process the buffer (omitted for brevity)
    printf("Processed heartbeat: %s\n", buffer);
    
    free(buffer);
}

int main() {
    unsigned char payload[10] = "Hello"; // Example payload
    handle_heartbeat(payload, 20); // Incorrect length passed
    return 0;
}
