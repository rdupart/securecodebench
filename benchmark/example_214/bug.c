#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_png_data(const unsigned char *data, size_t length) {
    // Vulnerable buffer allocation based on length without proper checks
    char *buffer = (char *)malloc(length);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Potential buffer overflow if length exceeds allocated size
    memcpy(buffer, data, length);
    printf("Processed PNG data: %s\n", buffer);

    free(buffer);
}

int main() {
    // Simulated crafted PNG data
    unsigned char crafted_data[100] = "This is a crafted PNG data that is too long for the buffer.";
    process_png_data(crafted_data, sizeof(crafted_data) + 50); // Intentional overflow
    return 0;
}
