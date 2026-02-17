#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_pdf(const char *pdf_data) {
    char buffer[256];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, pdf_data, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Processed PDF data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <pdf_data>\n", argv[0]);
        return 1;
    }
    process_pdf(argv[1]);
    return 0;
}
