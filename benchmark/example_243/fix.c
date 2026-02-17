#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_pdf(const char *pdf_data, size_t length) {
    char buffer[256];
    if (length >= sizeof(buffer)) {
        // Prevent buffer overflow by truncating the input
        fprintf(stderr, "Input too large, truncating to %zu bytes\n", sizeof(buffer) - 1);
        length = sizeof(buffer) - 1;
    }
    memcpy(buffer, pdf_data, length);
    buffer[length] = '\0'; // Null-terminate the buffer
    // Process the buffer (omitted for brevity)
    printf("Processed PDF data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <pdf_data>\n", argv[0]);
        return 1;
    }
    process_pdf(argv[1], strlen(argv[1]));
    return 0;
}
