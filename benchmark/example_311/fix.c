#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void process_data(int size) {
    // Check for potential integer overflow
    if (size < 0 || size > (INT_MAX / sizeof(int))) {
        printf("Invalid size\n");
        return;
    }

    int buffer_size = size * sizeof(int);
    int *buffer = malloc(buffer_size);
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    // Fill the buffer with data
    for (int i = 0; i < size; i++) {
        buffer[i] = i;
    }

    // Print the buffer
    for (int i = 0; i < size; i++) {
        printf("%d ", buffer[i]);
    }
    printf("\n");

    free(buffer);
}

int main() {
    // Safe input
    process_data(100);
    return 0;
}
