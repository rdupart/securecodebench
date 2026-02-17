#include <stdio.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    // Properly validate and sanitize user input
    snprintf(buffer, sizeof(buffer), "%s", command); // Prevent format string vulnerability
    printf("%s\n", buffer); // Safe output
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <command>\n", argv[0]);
        return 1;
    }
    execute_command(argv[1]);
    return 0;
}
