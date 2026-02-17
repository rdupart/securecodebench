#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_DATA_SIZE 1024

void process_image_data(char *data, size_t size) {
    char buffer[IMAGE_DATA_SIZE];

    // Vulnerable: does not check if size exceeds buffer size
    memcpy(buffer, data, size);
    printf("Processed image data: %s\n", buffer);
}

int main() {
    // Simulated crafted image data
    char *crafted_data = (char *)malloc(2048); // Larger than buffer
    memset(crafted_data, 'A', 2047);
    crafted_data[2047] = '\0'; // Null-terminate

    process_image_data(crafted_data, 2048); // Trigger vulnerability

    free(crafted_data);
    return 0;
}
