#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    // Vulnerability: using printf with user-controlled input, leading to format string vulnerability
    printf(input); // Potentially dangerous if input contains format specifiers
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }
    vulnerable_function(argv[1]);
    return EXIT_SUCCESS;
}
