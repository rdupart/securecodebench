#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_pdf(const char *pdf_data, size_t length) {
    char buffer[256];
    if (length > 256) {
        // Vulnerability: Buffer overflow if pdf_data is larger than buffer
        memcpy(buffer, pdf_data, length);
    }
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
