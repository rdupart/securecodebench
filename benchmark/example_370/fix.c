#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(unsigned int length, char *data) {
    if (length > 1000) {
        printf("Length exceeds maximum allowed size.\n");
        return;
    }

    // Prevent integer overflow by checking before multiplication
    if (length > (UINT_MAX / sizeof(char))) {
        printf("Length too large to allocate buffer safely.\n");
        return;
    }

    unsigned int buffer_size = length * sizeof(char);
    char *buffer = (char *)malloc(buffer_size);
    
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    memcpy(buffer, data, length);
    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    char *data = "Sample data";
    unsigned int length = 2000; // Simulating a safe scenario
    process_data(length, data);
    return 0;
}
