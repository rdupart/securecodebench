#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(int size) {
    // Simulating an integer underflow
    int buffer_size = size - 1; // Potential underflow if size is 0
    char *buffer = (char *)malloc(buffer_size);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    // Unsafe copying of data into the buffer
    memset(buffer, 'A', buffer_size); // This can lead to a heap buffer overflow
    buffer[buffer_size] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    process_data(0); // This will trigger the vulnerability
    return 0;
}
