#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), command);
    printf(buffer); // This is the vulnerable line
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return EXIT_FAILURE;
    }
    execute_command(argv[1]);
    return EXIT_SUCCESS;
}
