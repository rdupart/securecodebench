#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fixed_function(const char *input) {
    char buffer[256];
    // Fixed: use a safe format string
    snprintf(buffer, sizeof(buffer), "%s", input);
    printf("%s\n", buffer); // Safe output
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }
    fixed_function(argv[1]);
    return EXIT_SUCCESS;
}
