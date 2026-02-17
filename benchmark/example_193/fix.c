#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    // Properly format the output to avoid format string vulnerabilities
    snprintf(buffer, sizeof(buffer), "%s", command);
    printf("%s\n", buffer); // Fixed line
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return EXIT_FAILURE;
    }
    execute_command(argv[1]);
    return EXIT_SUCCESS;
}
