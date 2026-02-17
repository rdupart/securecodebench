#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

void GetEXIFProperty(uint32_t componentCount) {
    // Check for potential overflow before allocation
    if (componentCount > (UINT32_MAX / sizeof(uint32_t))) {
        fprintf(stderr, "Component count too large\n");
        return;
    }

    uint32_t size = componentCount * sizeof(uint32_t);
    uint32_t *components = (uint32_t *)malloc(size);
    
    if (components == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate processing the components
    for (uint32_t i = 0; i < componentCount; i++) {
        components[i] = i; // Safe access
    }

    free(components);
}

int main() {
    // Example of a large component count that could cause overflow
    GetEXIFProperty(UINT32_MAX); // This will now be handled safely
    return 0;
}
