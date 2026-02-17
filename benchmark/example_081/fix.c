#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];

    // Properly check length to prevent buffer overflow
    if (length >= sizeof(buffer)) {
        fprintf(stderr, "Error: Data length exceeds buffer size.\n");
        return; // Prevent overflow
    }

    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
}

int main() {
    // Simulating crafted MPEG-4 data
    char *crafted_data = (char *)malloc(300);
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0'; // Null-terminate

    process_mpeg4_data(crafted_data, 300); // This will now be safely handled

    free(crafted_data);
    return 0;
}
