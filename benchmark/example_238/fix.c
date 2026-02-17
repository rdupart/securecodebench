#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void gst_h264_parse_set_caps(const char *caps) {
    size_t len = strlen(caps);
    if (len == 0) {
        return; // Handle empty caps case
    }
    char *buffer = (char *)malloc(len + 1); // Allocate enough space
    if (!buffer) {
        return;
    }
    memcpy(buffer, caps, len); // Copying the correct length
    buffer[len] = '\0'; // Null-terminate the string

    // Process buffer...
    printf("Buffer: %s\n", buffer);
    free(buffer);
}

int main() {
    const char *caps = "some_h264_caps";
    gst_h264_parse_set_caps(caps);
    return 0;
}
