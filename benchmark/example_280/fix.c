#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

void process_data(uint32_t input) {
    uint32_t size = 100;
    if (input > UINT32_MAX - size) {
        fprintf(stderr, "Input too large, potential overflow detected\n");
        exit(EXIT_FAILURE);
    }
    uint32_t total_size = size + input; // Safe from overflow

    char *buffer = (char *)malloc(total_size);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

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
