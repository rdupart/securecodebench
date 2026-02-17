#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *input) {
    char buffer[256];
    // Fixed: using strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Processed document: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <document>\n", argv[0]);
        return 1;
    }
    process_document(argv[1]);
    return 0;
}
