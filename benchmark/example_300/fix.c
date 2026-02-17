#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void csr_update_fils_params_rso(int key_length) {
    // Validate key_length to prevent underflow
    if (key_length < 0) {
        printf("Invalid key length: %d\n", key_length);
        return; // Early exit on invalid input
    }

    unsigned int buffer_size = (unsigned int)(key_length + 256);
    char *buffer = (char *)malloc(buffer_size);
    if (buffer) {
        memset(buffer, 0, buffer_size);
        printf("Buffer allocated with size: %u\n", buffer_size);
        free(buffer);
    }
}

int main() {
    csr_update_fils_params_rso(-10); // No longer triggers vulnerability
    return 0;
}
