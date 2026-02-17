#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parseSINGTable(const char *data, size_t length) {
    char buffer[256]; // Fixed-size buffer
    if (length > sizeof(buffer) - 1) {
        // Prevent buffer overflow by limiting the copy size
        length = sizeof(buffer) - 1; // Adjust length to fit buffer
    }
    memcpy(buffer, data, length); // Safe copy
    buffer[length] = '\0'; // Null-terminate
    printf("Parsed data: %s\n", buffer);
}

int main() {
    // Simulating a long input that could cause overflow
    char longInput[512];
    memset(longInput, 'A', sizeof(longInput) - 1);
    longInput[511] = '\0'; // Null-terminate

    parseSINGTable(longInput, sizeof(longInput)); // Call with too much data
    return 0;
}
