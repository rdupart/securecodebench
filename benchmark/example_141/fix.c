#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void process_data(int data) {
    // Fixed code: check for potential integer overflow
    if (data < 0 || data > (INT_MAX / 4)) {
        fprintf(stderr, "Input data is too large, potential overflow.\n");
        exit(EXIT_FAILURE);
    }
    
    int size = data * 4;
    char *buffer = malloc(size);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    
    // Simulate processing
    for (int i = 0; i < size; i++) {
        buffer[i] = 'A'; // Write to buffer
    }
    
    printf("Processed data of size: %d\n", size);
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <data>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    int data = atoi(argv[1]);
    process_data(data);
    return EXIT_SUCCESS;
}
