#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void process_data(int size) {
    // Check for potential integer overflow
    if (size < 0 || size > (INT_MAX / sizeof(int))) {
        fprintf(stderr, "Invalid size: %d\n", size);
        exit(EXIT_FAILURE);
    }

    int buffer_size = size * sizeof(int);
    int *buffer = malloc(buffer_size);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Simulate processing data
    for (int i = 0; i < size; i++) {
        buffer[i] = i;
    }

    // Output the data
    for (int i = 0; i < size; i++) {
        printf("%d ", buffer[i]);
    }
    printf("\n");

    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <size>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int size = atoi(argv[1]);
    process_data(size);
    return EXIT_SUCCESS;
}
