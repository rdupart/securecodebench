#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_asset_entries(char *data, size_t length) {
    char buffer[256];
    
    // Vulnerable to buffer overflow
    if (length > 256) {
        printf("Error: Data length exceeds buffer size.\n");
        return;
    }
    
    // Potentially unsafe copy
    memcpy(buffer, data, length);
    buffer[length] = '\0'; // Null-terminate the string

    printf("Processed data: %s\n", buffer);
}

int main() {
    // Simulating a crafted Shockwave file input
    char *crafted_data = (char *)malloc(300); // 300 bytes, larger than buffer
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0'; // Null-terminate

    process_asset_entries(crafted_data, 300); // Call with oversized data

    free(crafted_data);
    return 0;
}
