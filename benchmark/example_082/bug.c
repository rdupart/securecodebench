#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];
    
    // Vulnerable: copying data without checking the length
    memcpy(buffer, data, length);
    
    // Use the buffer
    printf("Processed data: %s\n", buffer);
}

int main() {
    // Simulating crafted MPEG-4 data
    char *crafted_data = (char *)malloc(512);
    memset(crafted_data, 'A', 511);
    crafted_data[511] = '\0'; // Null-terminate

    // Call the vulnerable function
    process_mpeg4_data(crafted_data, 512); // Out-of-bounds write

    free(crafted_data);
    return 0;
}
