#include <stdio.h>
#include <stdlib.h>

void process_data(int size) {
    // Simulating an integer overflow vulnerability
    int buffer_size = size * 4; // Assume each element is 4 bytes
    int *buffer = malloc(buffer_size);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Simulate processing data
    for (int i = 0; i < size; i++) {
        buffer[i] = i; // Potential overflow if size is too large
    }

    free(buffer);
}

int main() {
    int size;
    printf("Enter size: ");
    scanf("%d", &size);
    process_data(size);
    return 0;
}
