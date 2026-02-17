#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length) {
    char buffer[256];
    if (length > sizeof(buffer)) {
        fprintf(stderr, "Error: Input data too large\n");
        return;
    }
    memcpy(buffer, data, length);
    buffer[length] = '\0';
    printf("Processed data: %s\n", buffer);
}

int main() {
    char *data = (char *)malloc(1024);
    memset(data, 'A', 1023);
    data[1023] = '\0'; // Null-terminate

    // Triggering the vulnerability
    process_mpeg4_data(data, 1024); // This should show an error message
    free(data);
    return 0;
}
