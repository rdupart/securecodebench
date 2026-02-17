#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_function(int size) {
    if (size <= 0) {
        printf("Invalid size\n");
        return;
    }

    // Ensure allocation_size is safe
    int allocation_size = size - 1;
    if (allocation_size <= 0) {
        printf("Invalid allocation size\n");
        return;
    }

    char *buffer = (char *)malloc(allocation_size);
    
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    // Fill the buffer safely
    memset(buffer, 'A', allocation_size);

    printf("Buffer allocated and filled\n");
    free(buffer);
}

int main() {
    safe_function(5); // Safe call
    return 0;
}
