#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_ext4_filesystem(const char *buffer, size_t size) {
    size_t offset = 0;
    
    // Ensure size is not larger than the buffer
    if (size > 1024) {
        size = 1024; // Prevent overflow
    }
    
    memcpy((char *)buffer + offset, (char *)buffer, size);
}

int main() {
    char *buffer = malloc(1024);
    read_ext4_filesystem(buffer, 2048); // Now safely handled
    free(buffer);
    return 0;
}
