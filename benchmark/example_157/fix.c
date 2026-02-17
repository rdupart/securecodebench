#include <stdio.h>
#include <stdlib.h>

void print_url(const char *url) {
    char buffer[256];
    // Fixed: Use a safe format string
    snprintf(buffer, sizeof(buffer), "%s", url);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ipp-url>\n", argv[0]);
        return EXIT_FAILURE;
    }
    print_url(argv[1]);
    return EXIT_SUCCESS;
}
