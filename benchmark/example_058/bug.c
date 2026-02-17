#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    // Potential buffer overflow vulnerability
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    vulnerable_function(argv[1]);
    return 0;
}
