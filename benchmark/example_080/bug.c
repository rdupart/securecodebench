#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];
    if (length > 512) { // Vulnerability: buffer overflow if length is greater than buffer size
        printf("Data length is too large\n");
        return;
    }
    memcpy(buffer, data, length); // Potential out-of-bounds read
    buffer[length] = '\0'; // Null-terminate
    printf("Processed data: %s\n", buffer);
}

int main() {
    char *data = (char *)malloc(1024);
    memset(data, 'A', 1024); // Fill with 'A's
    process_mpeg4_data(data, 1024); // Trigger vulnerability
    free(data);
    return 0;
}
