#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parsePowerPoint95(const char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow if input is larger than buffer size
    strcpy(buffer, input);
    printf("Parsed data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <powerpoint_file>\n", argv[0]);
        return 1;
    }
    parsePowerPoint95(argv[1]);
    return 0;
}
