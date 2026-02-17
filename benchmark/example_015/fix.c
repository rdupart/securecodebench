#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_jpeg2000_data(const unsigned char *data, size_t size) {
    // Proper buffer allocation
    if (size > 100) {
        fprintf(stderr, "Input size too large!\n");
        return; // Prevent buffer overflow
    }

    char *buffer = (char *)malloc(101); // Allocate enough space for null-termination
    if (buffer == NULL) {
        return; // Memory allocation failed
    }

    memcpy(buffer, data, size);
    buffer[size] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    // Simulating safe JPEG 2000 data
    unsigned char safe_data[99]; // Safe size
    memset(safe_data, 'A', sizeof(safe_data));

    // Call the fixed function
    process_jpeg2000_data(safe_data, sizeof(safe_data));

    return 0;
}
