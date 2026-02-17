#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_jpeg2000_data(const unsigned char *data, size_t size) {
    // Vulnerable buffer allocation
    char *buffer = (char *)malloc(100);
    if (buffer == NULL) {
        return; // Memory allocation failed
    }

    // Potential buffer overflow if size is greater than 100
    memcpy(buffer, data, size);
    buffer[size] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    // Simulating crafted JPEG 2000 data
    unsigned char crafted_data[200]; // Larger than the buffer
    memset(crafted_data, 'A', sizeof(crafted_data));

    // Call the vulnerable function
    process_jpeg2000_data(crafted_data, sizeof(crafted_data));

    return 0;
}
