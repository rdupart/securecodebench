#include <stdio.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), command);
    printf(buffer); // Improper validation of user input
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <command>\n", argv[0]);
        return 1;
    }
    execute_command(argv[1]);
    return 0;
}
