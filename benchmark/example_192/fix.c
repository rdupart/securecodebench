#include <stdio.h>
#include <stdlib.h>

void log_message(const char *message) {
    char buffer[256];
    // Fixed: Use a format string to prevent format string vulnerability
    snprintf(buffer, sizeof(buffer), "%s", message);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        return EXIT_FAILURE;
    }
    log_message(argv[1]);
    return EXIT_SUCCESS;
}
