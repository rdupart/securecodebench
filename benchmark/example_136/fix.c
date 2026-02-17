#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void process_dir_file(unsigned int size) {
    // Check for potential overflow before allocation
    if (size > (UINT_MAX / 1024)) {
        fprintf(stderr, "Size too large to allocate\n");
        return;
    }

    unsigned int buffer_size = size * 1024; // size in KB
    char *buffer = (char *)malloc(buffer_size);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulated processing of the buffer
    for (unsigned int i = 0; i < buffer_size; i++) {
        buffer[i] = 0; // Initialize buffer
    }

    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <size>\n", argv[0]);
        return 1;
    }

    unsigned int size = atoi(argv[1]);
    process_dir_file(size);

    return 0;
}
