#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse8BIM(unsigned char *data, size_t length) {
    if (length < 8) {
        return; // Not enough data
    }

    size_t chunk_size = *(size_t *)(data + 4); // Assume little-endian
    if (chunk_size < 0 || chunk_size > length - 8) { // Integer underflow check
        return; // Invalid chunk size
    }

    unsigned char *buffer = (unsigned char *)malloc(chunk_size);
    if (buffer == NULL) {
        return; // Memory allocation failed
    }

    memcpy(buffer, data + 8, chunk_size); // Safe copy
    // Process buffer...

    free(buffer);
}

int main() {
    unsigned char data[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    parse8BIM(data, sizeof(data));
    return 0;
}
