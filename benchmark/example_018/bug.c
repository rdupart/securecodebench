#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void BufferSubData(int size, const float *data) {
    float *buffer = (float *)malloc(size * sizeof(float));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    
    // Vulnerable: No bounds checking on size
    memcpy(buffer, data, size * sizeof(float));
    
    // Use buffer...
    
    free(buffer);
}

int main() {
    float data[10] = {0.0f};
    BufferSubData(20, data); // This will cause a buffer overflow
    return 0;
}
