#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void LoadEncoding(const char *input) {
    char buffer[64];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Loaded encoding: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <encoding>\n", argv[0]);
        return 1;
    }
    LoadEncoding(argv[1]);
    return 0;
}
