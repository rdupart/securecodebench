#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *input) {
    char buffer[64];
    // Vulnerable to buffer overflow if input exceeds 64 bytes
    strcpy(buffer, input);
    printf("Processed request: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    handle_request(argv[1]);
    return 0;
}
