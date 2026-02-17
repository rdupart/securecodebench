#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file_attachment(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Safe buffer size
    char buffer[256];
    size_t bytesRead;

    // Read file contents into buffer with proper bounds checking
    bytesRead = fread(buffer, 1, sizeof(buffer) - 1, file); // Prevent overflow
    buffer[bytesRead] = '\0'; // Null-terminate the buffer

    // Process the file (e.g., print its contents)
    printf("File contents: %s\n", buffer);

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_file_attachment(argv[1]);
    return EXIT_SUCCESS;
}
