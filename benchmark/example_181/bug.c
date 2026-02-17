#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void authenticate(const char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow if input exceeds 256 bytes
    strcpy(buffer, input);
    printf("Authenticated: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    authenticate(argv[1]);
    return 0;
}
