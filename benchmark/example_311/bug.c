#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(int size) {
    // Vulnerable to integer overflow
    if (size < 0) {
        printf("Invalid size\n");
        return;
    }

    // Simulating an integer overflow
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
    // Simulating a large input that causes overflow
    process_data(INT_MAX);
    return 0;
}
