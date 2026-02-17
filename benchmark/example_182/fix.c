#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_mxit_message(const char *message) {
    char buffer[64];

    // Safe copy with bounds checking
    strncpy(buffer, message, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate to prevent overflow

    // Use the buffer safely
    printf("Processed message: %s\n", buffer);
}

int main() {
    // Simulating a crafted message that exceeds buffer size
    char crafted_message[128] = "This is a crafted message that exceeds the buffer size and causes overflow.";
    handle_mxit_message(crafted_message);
    return 0;
}
