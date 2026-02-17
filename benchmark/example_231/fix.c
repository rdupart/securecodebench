#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_meta_action(char *data, size_t length) {
    char buffer[256];
    
    // Fixed code: bounds checking before copying
    if (length > 0 && length < sizeof(buffer)) {
        memcpy(buffer, data, length);
        buffer[length] = '\0'; // Ensure null-termination
    } else {
        fprintf(stderr, "Error: data length exceeds buffer size\n");
        return;
    }
    
    // Process the buffer (not shown)
    printf("Processed: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    // Simulating reading from a crafted file
    char *crafted_data = (char *)malloc(300);
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0'; // Null-terminate
    
    process_meta_action(crafted_data, 300); // Length exceeds buffer size
    
    free(crafted_data);
    return 0;
}
