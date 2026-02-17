#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_key_mapping(const char *input) {
    char buffer[64]; // Fixed-size buffer
    // Use strncpy to prevent overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate
    printf("Processed key mapping: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <key_mapping>\n", argv[0]);
        return 1;
    }
    process_key_mapping(argv[1]);
    return 0;
}
