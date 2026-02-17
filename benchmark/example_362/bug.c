#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void setrow(unsigned char *src, int width, int height, int row) {
    if (row < 0 || row >= height) {
        return; // Out of bounds check
    }
    
    unsigned char *buffer = (unsigned char *)malloc(width);
    if (buffer == NULL) {
        return; // Memory allocation failure
    }
    
    // Vulnerable to out-of-bounds read if src is not properly validated
    memcpy(buffer, src + row * width, width); // Potential out-of-bounds read
    // Process buffer...
    
    free(buffer);
}

int main() {
    unsigned char *data = (unsigned char *)malloc(100); // Example data
    setrow(data, 10, 10, 15); // This will trigger the vulnerability
    free(data);
    return 0;
}
