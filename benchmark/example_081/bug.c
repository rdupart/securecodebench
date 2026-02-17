#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];
    
    // Vulnerable to buffer overflow if length exceeds buffer size
    if (length > 256) {
        // This can lead to memory corruption
        memcpy(buffer, data, length);
    } else {
        memcpy(buffer, data, length);
        buffer[length] = '\0'; // Null-terminate the string
    }

    printf("Processed data: %s\n", buffer);
}

int main() {
    // Simulating crafted MPEG-4 data
    char *crafted_data = (char *)malloc(300);
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0'; // Null-terminate

    process_mpeg4_data(crafted_data, 300); // This will trigger the vulnerability

    free(crafted_data);
    return 0;
}
