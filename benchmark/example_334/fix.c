#include <stdio.h>
#include <stdlib.h>

void fixed_function(const char *input) {
    char buffer[256];
    // Properly handle the input to prevent format string vulnerability
    snprintf(buffer, sizeof(buffer), "%s", input); // Specify format
    printf("%s\n", buffer); // Use a format string
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }
    fixed_function(argv[1]);
    return EXIT_SUCCESS;
}
