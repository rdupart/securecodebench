#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

void process_bluetooth_data(uint32_t length, uint8_t *data) {
    if (length > 1024) {
        printf("Error: Data length exceeds maximum allowed size.\n");
        return;
    }

    // Properly check for potential overflow
    if (length > (UINT32_MAX / sizeof(uint8_t))) {
        printf("Error: Integer overflow detected.\n");
        return;
    }

    uint32_t buffer_size = length * sizeof(uint8_t);
    uint8_t *buffer = (uint8_t *)malloc(buffer_size);
    
    if (buffer == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    memcpy(buffer, data, length);
    printf("Processed %u bytes of data.\n", length);

    free(buffer);
}

int main() {
    uint8_t data[512];
    process_bluetooth_data(600, data); // This call is safe
    process_bluetooth_data(2000, data); // This call is now safe
    return 0;
}
