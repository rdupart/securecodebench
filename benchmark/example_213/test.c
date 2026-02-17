#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_pdf(const char *pdf_data) {
    char buffer[256];
    strcpy(buffer, pdf_data); // Vulnerable line
    printf("Processed PDF data: %s\n", buffer);
}

int main() {
    // Create a long string to trigger the buffer overflow
    char long_pdf_data[300];
    memset(long_pdf_data, 'A', sizeof(long_pdf_data) - 1);
    long_pdf_data[sizeof(long_pdf_data) - 1] = '\0'; // Null-terminate

    process_pdf(long_pdf_data); // This will cause a buffer overflow
    return 0;
}
