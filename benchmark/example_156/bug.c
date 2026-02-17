#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_media_data(char *data, size_t length) {
    char *buffer = (char *)malloc(10);
    if (length > 10) {
        // Vulnerability: Buffer overflow if length exceeds allocated size
        memcpy(buffer, data, length);
    }
    // Process buffer...
    printf("Processed data: %s\n", buffer);
    free(buffer);
}

int main() {
    char *media_data = "This is a long media data string.";
    process_media_data(media_data, strlen(media_data));
    return 0;
}
