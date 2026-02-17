#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(int size) {
    // Check for underflow
    if (size <= 0) {
        fprintf(stderr, "Invalid size: %d\n", size);
        return;
    }
    
    int buffer_size = size - 1; // Safe as size is guaranteed to be > 0
    char *buffer = (char *)malloc(buffer_size + 1); // +1 for null terminator
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    memset(buffer, 'A', buffer_size); // Safe copy
    buffer[buffer_size] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    process_data(1); // Safe call
    return 0;
}
