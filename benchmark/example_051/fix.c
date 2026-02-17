#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_asset_entries(char *data, size_t length) {
    char buffer[256];

    // Check for length before copying
    if (length >= sizeof(buffer)) {
        printf("Error: Data length exceeds buffer size.\n");
        return;
    }

    // Safe copy with size limit
    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
}

int main() {
    char *crafted_data = (char *)malloc(300);
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0';

    process_asset_entries(crafted_data, 300); // Call with oversized data

    free(crafted_data);
    return 0;
}
