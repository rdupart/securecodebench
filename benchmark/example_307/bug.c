#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_ext4_filesystem(const char *buffer, size_t size) {
    size_t offset = 0;
    size_t length = size; // Assume length is derived from the filesystem structure

    // Vulnerable memcpy that can cause an underflow
    if (length < 0) { // This check is flawed; length should be unsigned
        length = 0; // Underflow can occur here if size is large
    }
    memcpy((char *)buffer + offset, (char *)buffer, length);
}

int main() {
    char *buffer = malloc(1024);
    read_ext4_filesystem(buffer, 2048); // Trigger the vulnerability
    free(buffer);
    return 0;
}
