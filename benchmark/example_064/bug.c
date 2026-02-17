#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_string>\n", argv[0]);
        return 1;
    }
    vulnerable_function(argv[1]);
    return 0;
}
