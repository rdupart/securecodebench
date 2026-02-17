#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];

    // Fixed: Check the length before copying
    if (length > sizeof(buffer) - 1) {
        fprintf(stderr, "Error: Data length exceeds buffer size.\n");
        return;
    }
    
    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Ensure null-termination

    // Use the buffer
    printf("Processed data: %s\n", buffer);
}

int main() {
    // Simulating crafted MPEG-4 data
    char *crafted_data = (char *)malloc(512);
    memset(crafted_data, 'A', 511);
    crafted_data[511] = '\0'; // Null-terminate

    // Call the fixed function
    process_mpeg4_data(crafted_data, 512); // Now safe

    free(crafted_data);
    return 0;
}
