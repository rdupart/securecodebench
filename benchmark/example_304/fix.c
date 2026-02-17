#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_HEADER_SIZE 8

void process_font_data(unsigned char *data, size_t data_length) {
    if (data_length < MIN_HEADER_SIZE) {
        printf("Data length is too small.\n");
        return;
    }

    // Simulate reading a segment header from the data
    size_t segment_header_size = data[0]; // Assume first byte indicates size

    // Check for potential integer underflow
    if (segment_header_size > SIZE_MAX - MIN_HEADER_SIZE) {
        printf("Invalid segment header size.\n");
        return;
    }

    size_t total_size = segment_header_size + MIN_HEADER_SIZE;

    unsigned char *buffer = malloc(total_size);
    if (!buffer) {
        printf("Memory allocation failed.\n");
        return;
    }

    memcpy(buffer, data, total_size); // Safe copy
    printf("Processed font data successfully.\n");
    free(buffer);
}

int main() {
    unsigned char data[10] = {0xFF}; // Simulate received data
    process_font_data(data, sizeof(data));
    return 0;
}
