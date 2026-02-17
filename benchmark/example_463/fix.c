#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void SafeMacFilter(const char *input) {
    char buffer[64]; // Fixed buffer size
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <mac_address>\n", argv[0]);
        return 1;
    }
    SafeMacFilter(argv[1]);
    return 0;
}
