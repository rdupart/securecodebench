#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(unsigned int length, char *data) {
    // Check for potential integer overflow
    if (length > (SIZE_MAX / sizeof(char))) {
        fprintf(stderr, "Invalid length: overflow detected\n");
        return;
    }
    
    unsigned int buffer_size = length * sizeof(char);
    char *buffer = (char *)malloc(buffer_size);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Ensure we do not copy more than allocated
    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    char *input_data = "Example data";
    unsigned int length = 100; // Safe length
    process_data(length, input_data);
    return 0;
}
