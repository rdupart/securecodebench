#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_iwork_file(const char *file_content) {
    char buffer[256]; // Fixed-size buffer
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, file_content, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate the buffer
    printf("Processed content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <iWork file content>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_iwork_file(argv[1]);
    return EXIT_SUCCESS;
}
