#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void gst_h264_parse_set_caps(const char *caps) {
    size_t len = strlen(caps);
    char *buffer = (char *)malloc(len + 1); // Off-by-one error here
    if (!buffer) {
        return;
    }
    memcpy(buffer, caps, len); // Copying without null-terminating
    buffer[len] = '\0'; // This line should be safe, but if len is 0, it causes an issue

    // Process buffer...
    printf("Buffer: %s\n", buffer);
    free(buffer);
}

int main() {
    const char *caps = "some_h264_caps";
    gst_h264_parse_set_caps(caps);
    return 0;
}
