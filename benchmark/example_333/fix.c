#include <stdio.h>
#include <stdlib.h>

void fixed_function(const char *template) {
    char buffer[256];
    // Fixed by using a safe format string
    snprintf(buffer, sizeof(buffer), "%s", template);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <template>\n", argv[0]);
        return EXIT_FAILURE;
    }
    fixed_function(argv[1]);
    return EXIT_SUCCESS;
}
