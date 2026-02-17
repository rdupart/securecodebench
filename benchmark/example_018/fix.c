#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void BufferSubData(int size, const float *data) {
    if (size <= 0) {
        fprintf(stderr, "Invalid size\n");
        return;
    }

    float *buffer = (float *)malloc(size * sizeof(float));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Fixed: Ensure we do not overflow buffer
    memcpy(buffer, data, size * sizeof(float));
    
    // Use buffer...
    
    free(buffer);
}

int main() {
    float data[10] = {0.0f};
    BufferSubData(10, data); // Safe usage
    return 0;
}
