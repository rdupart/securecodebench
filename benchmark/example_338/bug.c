#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void sycc422_to_rgb(uint8_t *input, int width, int height, uint8_t *output) {
    int size = width * height * 3; // RGB size
    if (size < 0) { // Integer overflow check
        return; // Avoid negative size
    }
    output = (uint8_t *)malloc(size);
    if (!output) {
        return; // Allocation failed
    }
    
    // Simulated processing (vulnerable to overflow)
    for (int i = 0; i < size; i++) {
        output[i] = input[i % (width * height * 2)]; // Potential out-of-bounds read
    }
    
    free(output);
}
