#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void process_rtf_data(const char *rtf_data) {
    char buffer[256]; // Fixed-size buffer
    // Vulnerable to buffer overflow if rtf_data is larger than buffer
    strcpy(buffer, rtf_data);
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
