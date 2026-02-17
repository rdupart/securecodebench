#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void process_rtf_data(const char *rtf_data) {
    char buffer[256]; // Fixed-size buffer
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, rtf_data, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Processed RTF Data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <rtf_data>\n", argv[0]);
        return 1;
    }
    process_rtf_data(argv[1]);
    return 0;
}
