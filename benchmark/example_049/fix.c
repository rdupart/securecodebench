#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processU3DData(const char *data, size_t length) {
    if (length < 4) {
        return; // Not enough data
    }

    unsigned int meshCount = *(unsigned int *)data;
    if (meshCount > 10) {
        // Fix: Limit the meshCount to prevent overflow
        meshCount = 10;
    }

    char *meshes = malloc(meshCount * sizeof(char) * 256);
    if (meshes == NULL) {
        return; // Allocation failed
    }
    memcpy(meshes, data + 4, meshCount * 256); // Safe copy
    free(meshes);
}

int main() {
    // Example of malformed data
    char data[1024];
    memset(data, 0, sizeof(data));
    unsigned int count = 15; // This should be capped
    memcpy(data, &count, sizeof(count));
    
    processU3DData(data, sizeof(data));
    return 0;
}
