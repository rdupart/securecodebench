#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(const char *input) {
    char buffer[64];
    // Fixed: Using strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensuring null termination
    printf("Processed data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    process_data(argv[1]);
    return 0;
}
