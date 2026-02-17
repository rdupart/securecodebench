#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void process_data(int size) {
    // Check for potential overflow
    if (size < 0 || size > (INT_MAX / 4)) {
        fprintf(stderr, "Invalid size: %d\n", size);
        exit(EXIT_FAILURE);
    }

    int buffer_size = size * 4; // Assume each element is 4 bytes
    int *buffer = malloc(buffer_size);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Simulate processing data
    for (int i = 0; i < size; i++) {
        buffer[i] = i; // Safe now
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
