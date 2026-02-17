#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(unsigned int length, char *data) {
    // Vulnerable to integer overflow if length is too large
    unsigned int buffer_size = length * sizeof(char);
    
    // Potentially dangerous allocation
    char *buffer = (char *)malloc(buffer_size);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Copy data into buffer without checking length
    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    char *input_data = "Example data";
    unsigned int length = 1000000000; // Simulating a large length
    process_data(length, input_data);
    return 0;
}
