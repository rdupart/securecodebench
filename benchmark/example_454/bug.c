#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parseSINGTable(const char *data, size_t length) {
    char buffer[256]; // Fixed-size buffer
    if (length > 256) {
        // Vulnerability: Buffer overflow if data length exceeds buffer size
        memcpy(buffer, data, length); // Unsafe copy
        buffer[255] = '\0'; // Null-terminate
    }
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
