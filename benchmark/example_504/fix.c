#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file(const char *filename, size_t size) {
    char *buffer;

    // Ensure size is not too small to prevent underflow
    if (size < 10) {
        size = 10; // Default minimum size
    }

    // Prevent integer underflow
    if (size < 10) {
        fprintf(stderr, "Invalid size: %zu\n", size);
        exit(EXIT_FAILURE);
    }

    size_t actual_size = size - 10; // Safe now since size >= 10
    buffer = (char *)malloc(actual_size);
    if (buffer == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    // Use the buffer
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
