#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *input) {
    char buffer[64]; // Fixed buffer
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate
    printf("Processed input: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input>\n", argv[0]);
        return 1;
    }
    handle_request(argv[1]);
    return 0;
}
