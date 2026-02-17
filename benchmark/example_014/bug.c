#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file_attachment(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Vulnerable buffer size
    char buffer[256];
    size_t bytesRead;

    // Read file contents into buffer without proper bounds checking
    bytesRead = fread(buffer, 1, 512, file); // Potential buffer overflow
    if (bytesRead > sizeof(buffer)) {
        printf("Buffer overflow detected!\n");
    } else {
        // Process the file (e.g., print its contents)
        printf("File contents: %s\n", buffer);
    }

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
