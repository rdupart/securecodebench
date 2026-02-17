#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_media_data(char *data, size_t length);

int main() {
    // Test case that triggers the vulnerability
    char *media_data = "This is a long media data string that exceeds the buffer size.";
    process_media_data(media_data, strlen(media_data)); // This will cause a buffer overflow
    return 0;
}
