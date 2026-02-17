#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_png_data(const unsigned char *data, size_t length) {
    // Properly check the length before allocating memory
    if (length > 100) { // Assuming 100 is the maximum expected size
        fprintf(stderr, "Data length exceeds maximum allowed size\n");
        return;
    }

    char *buffer = (char *)malloc(length);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    memcpy(buffer, data, length);
    printf("Processed PNG data: %s\n", buffer);

    free(buffer);
}

int main() {
    // Simulated crafted PNG data
    unsigned char crafted_data[100] = "This is a crafted PNG data.";
    process_png_data(crafted_data, sizeof(crafted_data)); // No overflow
    return 0;
}
