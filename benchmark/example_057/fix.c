#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(const char *input) {
    char buffer[256];
    // Fixed: ensure input is null-terminated and within bounds
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate to prevent overflow
    printf("Processed data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    process_data(argv[1]);
    return 0;
}
