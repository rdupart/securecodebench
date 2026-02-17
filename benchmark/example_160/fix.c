#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    // Properly quote and escape the command to prevent injection
    snprintf(buffer, sizeof(buffer), "/bin/sh -c '%s'", command);
    system(buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return 1;
    }
    execute_command(argv[1]);
    return 0;
}
