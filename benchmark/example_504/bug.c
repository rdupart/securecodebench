#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file(const char *filename, size_t size) {
    char *buffer;

    // Potential integer underflow leading to heap buffer overflow
    if (size < 10) {
        size = 10; // Default minimum size
    }

    // Simulating an integer underflow
    size_t actual_size = size - 10; // Underflow if size < 10
    buffer = (char *)malloc(actual_size);
    if (buffer == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    // Use the buffer (vulnerable code)
    memset(buffer, 0, actual_size);
    printf("Buffer allocated with size: %zu\n", actual_size);
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <filename> <size>\n", argv[0]);
        return EXIT_FAILURE;
    }

    size_t size = strtoul(argv[2], NULL, 10);
    process_file(argv[1], size);
    return EXIT_SUCCESS;
}
