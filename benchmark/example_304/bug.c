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
    size_t total_size = segment_header_size + MIN_HEADER_SIZE;

    // Vulnerable to integer underflow if segment_header_size is small
    unsigned char *buffer = malloc(total_size);
    if (!buffer) {
        printf("Memory allocation failed.\n");
        return;
    }

    memcpy(buffer, data, total_size); // Potential buffer overflow here
    printf("Processed font data successfully.\n");
    free(buffer);
}

int main() {
    unsigned char data[10] = {0xFF}; // Simulate received data
    process_font_data(data, sizeof(data));
    return 0;
}
