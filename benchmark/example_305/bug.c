#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void MP4_EIA608_Convert(uint8_t *data, size_t size) {
    if (size < 4) {
        return; // Not enough data
    }
    
    // Simulating an integer underflow vulnerability
    size_t output_size = size - 4; // Potential underflow if size is less than 4
    uint8_t *output = malloc(output_size);
    
    if (!output) {
        return; // Memory allocation failure
    }
    
    // Copying data (vulnerable to buffer overflow)
    for (size_t i = 0; i < output_size; i++) {
        output[i] = data[i];
    }
    
    // Use output...
    free(output);
}

int main() {
    uint8_t data[4] = {0, 1, 2, 3};
    MP4_EIA608_Convert(data, 3); // This will cause an underflow
    return 0;
}
