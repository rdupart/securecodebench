#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_function(const char *input) {
    char buffer[64]; // Fixed-size buffer
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    safe_function(argv[1]);
    return 0;
}
