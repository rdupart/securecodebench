#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(const char *header) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), header);
    printf(buffer); // Unsafe: user-controlled format string
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <header>\n", argv[0]);
        return 1;
    }
    process_request(argv[1]);
    return 0;
}
