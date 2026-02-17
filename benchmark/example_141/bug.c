#include <stdio.h>
#include <stdlib.h>

void process_data(int data) {
    // Vulnerable code: potential integer overflow
    int size = data * 4; // Assume data is user-controlled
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
