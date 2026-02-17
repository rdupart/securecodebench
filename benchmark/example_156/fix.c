#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_media_data(char *data, size_t length) {
    // Fixed: Allocate enough memory based on the length of data
    char *buffer = (char *)malloc(length + 1); // +1 for null terminator
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }
    // Ensure we do not copy more than the allocated size
    if (length > 0) {
        memcpy(buffer, data, length);
        buffer[length] = '\0'; // Null terminate the string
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
