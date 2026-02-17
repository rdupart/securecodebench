#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(const char *header) {
    char buffer[256];
    // Properly handle the format string
    snprintf(buffer, sizeof(buffer), "%s", header); // Fixed: user input is treated as data
    printf("%s\n", buffer); // Safe: format string is constant
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <header>\n", argv[0]);
        return 1;
    }
    process_request(argv[1]);
    return 0;
}
