#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(unsigned char *data, size_t length) {
    if (length < 8) {
        return; // Not enough data
    }

    // Safely calculate buffer size and ensure it's within limits
    size_t buffer_size = data[0] + data[1];
    if (buffer_size > 1024) { // Arbitrary limit to prevent overflow
        buffer_size = 1024;
    }
    
    unsigned char *buffer = (unsigned char *)malloc(buffer_size);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    // Initialize buffer to avoid using uninitialized memory
    memset(buffer, 0, buffer_size);
    
    // Ensure we do not read out of bounds
    size_t data_length = length - 2; // Adjust for header
    if (data_length > buffer_size) {
        data_length = buffer_size;
    }
    
    for (size_t i = 0; i < data_length; i++) {
        buffer[i] = data[i + 2];
    }

    printf("Processed %zu bytes of MPEG-4 data.\n", buffer_size);
    free(buffer);
}

int main() {
    unsigned char mpeg4_data[] = {0x05, 0x03, 0x01, 0x02, 0x03}; // Example data
    process_mpeg4_data(mpeg4_data, sizeof(mpeg4_data));
    return 0;
}
