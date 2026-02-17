#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void GetEXIFProperty(uint32_t componentCount) {
    // Simulating an integer overflow vulnerability
    uint32_t size = componentCount * sizeof(uint32_t);
    uint32_t *components = (uint32_t *)malloc(size);
    
    if (components == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate processing the components
    for (uint32_t i = 0; i < componentCount; i++) {
        components[i] = i; // Potential out-of-bounds access if componentCount is too large
    }

    free(components);
}

int main() {
    // Example of a large component count that could cause overflow
    GetEXIFProperty(UINT32_MAX); // This will cause an overflow
    return 0;
}
