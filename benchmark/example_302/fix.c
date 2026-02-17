#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_jpeg(const unsigned char *data, size_t length) {
    unsigned int header_size = 10; // Assume a fixed header size
    if (length < header_size) {
        printf("Error: Data too short\n");
        return;
    }

    // Simulate reading a length from the JPEG data
    unsigned int img_length = (unsigned int)data[header_size - 1]; // Potential underflow
    if (img_length < 5) {
        printf("Error: Invalid image length\n");
        return; // Prevent underflow
    }
    img_length -= 5;

    // Check for buffer overflow
    if (img_length > sizeof(buffer)) {
        printf("Error: Image length exceeds buffer size\n");
        return;
    }

    unsigned char buffer[100];
    memcpy(buffer, data + header_size, img_length); // Safe copy operation
}

int main() {
    unsigned char jpeg_data[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    parse_jpeg(jpeg_data, sizeof(jpeg_data));
    return 0;
}
