#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void process_data(uint32_t input) {
    // Simulating an operation that could lead to an integer overflow
    uint32_t size = 100;
    uint32_t total_size = size + input; // Potential integer overflow

    // Allocate memory based on the total_size
    char *buffer = (char *)malloc(total_size);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Use the buffer
    for (uint32_t i = 0; i < total_size; i++) {
        buffer[i] = 'A'; // Writing to the buffer
    }

    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint32_t input = atoi(argv[1]);
    process_data(input);
    return EXIT_SUCCESS;
}
