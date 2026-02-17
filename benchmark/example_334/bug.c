#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), input);
    printf(buffer); // This line is vulnerable
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }
    vulnerable_function(argv[1]);
    return EXIT_SUCCESS;
}
