#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(int size) {
    if (size < 0) {
        printf("Invalid size\n");
        return;
    }

    // Potential integer underflow leading to heap-buffer overflow
    int allocation_size = size - 1;
    char *buffer = (char *)malloc(allocation_size);
    
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    // Simulate a buffer overflow
    memset(buffer, 'A', allocation_size + 10); // overflow

    printf("Buffer allocated and filled\n");
    free(buffer);
}

int main() {
    vulnerable_function(-5); // This will cause an integer underflow
    return 0;
}
