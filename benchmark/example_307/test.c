#include <stdio.h>
#include <stdlib.h>

void read_ext4_filesystem(const char *buffer, size_t size);

int main() {
    char *buffer = malloc(1024);
    // This call will trigger the vulnerability
    read_ext4_filesystem(buffer, (size_t)-1); // Pass a large value
    free(buffer);
    return 0;
}
