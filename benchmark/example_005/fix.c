#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_heartbeat(unsigned char *payload, size_t payload_length) {
    if (payload_length > 16) { // Limit the maximum payload length
        fprintf(stderr, "Payload length exceeds maximum allowed\n");
        return;
    }

    size_t buffer_length = payload_length + 3; // Correct length calculation
    unsigned char *buffer = malloc(buffer_length);
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Safely copy data into the buffer
    memcpy(buffer, payload, payload_length);

    // Process the buffer (omitted for brevity)
    printf("Processed heartbeat: %s\n", buffer);
    
    free(buffer);
}

int main() {
    unsigned char payload[10] = "Hello"; // Example payload
    handle_heartbeat(payload, 5); // Correct length passed
    return 0;
}
