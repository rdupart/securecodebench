#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void LoadEncoding(const char *input) {
    char buffer[64];
    // Vulnerable to buffer overflow
    strcpy(buffer, input);
    printf("Loaded encoding: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <encoding>\n", argv[0]);
        return 1;
    }
    LoadEncoding(argv[1]);
    return 0;
}
