#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void MP4_EIA608_Convert(uint8_t *data, size_t size) {
    if (size < 4) {
        return; // Not enough data
    }
    
    // Correctly handle the size to prevent underflow
    size_t output_size = size - 4;
    if (output_size > size) {
        return; // Prevent underflow
    }
    
    uint8_t *output = malloc(output_size);
    
    if (!output) {
        return; // Memory allocation failure
    }
    
    // Copying data safely
    for (size_t i = 0; i < output_size; i++) {
        output[i] = data[i];
    }
    
    // Use output...
    free(output);
}

int main() {
    uint8_t data[4] = {0, 1, 2, 3};
    MP4_EIA608_Convert(data, 3); // Safe now
    return 0;
}
