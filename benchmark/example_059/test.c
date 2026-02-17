#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_DATA_SIZE 1024

void process_image_data(char *data, size_t size);

int main() {
    // Simulated crafted image data
    char *crafted_data = (char *)malloc(2048); // Larger than buffer
    memset(crafted_data, 'A', 2047);
    crafted_data[2047] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    process_image_data(crafted_data, 2048); // Trigger vulnerability

    free(crafted_data);
    return 0;
}
