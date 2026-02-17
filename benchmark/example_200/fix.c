#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void process_data(char *input) {
    char buffer[BUFFER_SIZE];
    // Fixed: use snprintf to prevent buffer overflow
    snprintf(buffer, sizeof(buffer), "%s", input); // Safe copy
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
