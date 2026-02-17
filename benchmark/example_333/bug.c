#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(const char *template) {
    char buffer[256];
    // Vulnerable to format string attack
    sprintf(buffer, template);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <template>\n", argv[0]);
        return EXIT_FAILURE;
    }
    vulnerable_function(argv[1]);
    return EXIT_SUCCESS;
}
