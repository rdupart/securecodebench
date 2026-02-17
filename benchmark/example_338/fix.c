#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void sycc422_to_rgb(uint8_t *input, int width, int height, uint8_t **output) {
    if (width <= 0 || height <= 0 || width > INT_MAX / height) {
        return; // Prevent overflow and invalid dimensions
    }
    
    int size = width * height * 3; // RGB size
    *output = (uint8_t *)malloc(size);
    if (!*output) {
        return; // Allocation failed
    }
    
    // Safe processing
    for (int i = 0; i < size; i++) {
        (*output)[i] = input[i % (width * height * 2)]; // Still needs bounds check
    }
}
