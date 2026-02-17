#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];
    if (length > sizeof(buffer)) { // Proper bounds checking
        fprintf(stderr, "Error: Input data too large\n");
        return;
    }
    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Ensure null-termination
    printf("Processed data: %s\n", buffer);
}

int main() {
    // Simulated MPEG-4 data input
    char *data = (char *)malloc(1024);
    memset(data, 'A', 1023);
    data[1023] = '\0'; // Null-terminate

    process_mpeg4_data(data, 1024); // This will now be handled safely
    free(data);
    return 0;
}
