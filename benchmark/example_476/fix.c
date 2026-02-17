#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *doc) {
    char buffer[256];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, doc, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Processed document: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <document>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_document(argv[1]);
    return EXIT_SUCCESS;
}
