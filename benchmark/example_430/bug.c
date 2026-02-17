#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void yajl_string_decode(const char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow if input is larger than buffer
    sprintf(buffer, "Decoded string: %s", input);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <json_string>\n", argv[0]);
        return EXIT_FAILURE;
    }
    yajl_string_decode(argv[1]);
    return EXIT_SUCCESS;
}
